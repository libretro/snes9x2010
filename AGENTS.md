# AGENTS.md

Instructions for anyone, human or agent, changing snes9x2010. Read the
section that covers the code you touch before touching it.

## Ground rules

- **C89 for new code.** A new source file is C89 that MSVC compiles:
  `/* */` comments, declarations at the top of a block.
- **No locks, no sleeps.** Threads hand work over through retro_atomic,
  SPSC rings and eventcount park/wake. No mutex, no spinning, no sleep
  or wall-clock poll: a thread waits on a real event.
- **Zero-copy.** Content is read in place where it already is - a
  mapping, a decoder's buffer - and lent rather than copied. Every copy
  on a data path is one to remove.
- **Nothing allocated during play.** Buffers are sized and allocated at
  load or on a resolution change, never per frame.
- **Self-contained build.** The core builds from this tree with no
  system development packages; what it needs is in the tree.
- **Every fix ships with its test**, which fails on the broken code and
  passes on the fix.
- **Both toolchains.** A change is built on Linux and cross-compiled for
  Windows with mingw-w64 before it goes in.

## libretro-common: RetroArch first

`libretro/libretro-common/` is a copy of RetroArch's `libretro-common/`
(https://github.com/libretro/RetroArch), file for file. No file there is
ever edited in this core.

- **Upstream first.** Anything the core needs changed in libretro-common
  - a fix, a new function, a new mode of an existing one - is made in
  RetroArch's `libretro-common/` first, as a patch against RetroArch,
  with its test under `libretro-common/samples/`. Once RetroArch has it,
  the core takes it by a resync. A core adaptation that is not a
  libretro-common change goes in the core's own files.
- **A resync is a copy, never a merge.** Every file here that RetroArch
  has is replaced by RetroArch's, so a change made only here is deleted
  by the next resync. Before one, compare the two: anything this copy has
  that RetroArch's lacks goes upstream first.
- **Bring in what the new files need.** A synced file that now needs
  another (a new source, a new header) brings it along, and the new
  source is added to every build that lists its neighbour: the
  Makefiles, the Android and CMake builds, the test scripts.
- **Follow moved declarations.** Where a function moved to another
  header, every call site includes the new one. A clean build of the
  core has no implicit-declaration warning: GCC 14 makes it an error, and
  older compilers cut the returned pointer to an int.

## CPU: idle loops

A game waiting for an interrupt spins on a few instructions. The core
adds those trips to the clock instead of executing them
(`S9xIdleLoopProbe`, `S9xIdleLoopWait` in `src/cpuexec.c`), and
the frames and samples must come out exactly as if it had not.

- **The first trip is executed and taken down**, and that is the loop:
  with its branches, calls and changes of width. What it may contain is
  in `S9xIdleLoopOp`: instructions that read memory or work on
  registers. The wait is over when the CPU goes another way.
- **A call writes to the stack.** It is only no effect if the same was
  there already, which `S9xIdleLoopCall` looks at each time.
- **Two kinds of loops count**, and only those: one `INC` or `DEC` of a
  location in work RAM that nothing else in the loop sees, or nothing but
  `DEX`, `DEY`, `INX` or `INY` and its branch. `S9xIdleLoopClose` refuses
  the others, and `S9xIdleLoopLeft` says how many trips there are.
- **When a trip looks for events is measured**, not decoded: in one trip
  there is an event at each of those (`HC_LISTEN_EVENT`). Whatever ends
  that trip early has to call `S9xIdleLoopListenEnd`.
- **HDMA goes on in a wait** unless a channel reaches `$2180` or `$2133`
  (`S9xIdleLoopHDMA`). It can read where there is no memory, and then it
  gets `OpenBus` as it is at that point of the trip: that is measured
  along with the event checks.
- **`S9xIdleLoopLine` is `S9xDoNextEvent` for a line in which the CPU
  only waits.** What is changed in one of them has to be in the other.
- **A read decoding cannot judge counts as an effect**
  (`IdleLoop.Effects`): any that leaves directly mapped memory. Anything
  else that can change what the CPU observes between two of its own
  instructions, such as a coprocessor stepped from the main loop, is kept
  out by `S9xIdleLoopAllowed`.
- **A register read is only treated as a plain read** when a second read
  finds the same state, and then with the point on the clock where its
  answer can change recorded in `IdleLoop.Limit`, as `$4212` does.
- **A trip that has been measured is kept past an event**
  (`IdleLoop.Trip`) while nothing but the CPU has written to memory. HDMA
  through `$2180` or in reverse, and cheats, set it to 0. Anything new
  that writes memory while the CPU waits has to do the same.
- **Nothing for this goes in an opcode, a bus access or an event.** The
  detector asks once a scanline and runs on the main loop's
  `CPU.Flags` path. A few cycles in every event is 1% of a frame.
- **Work must not look like a wait for long.** A probe that finds work
  costs as much as some hundred instructions, so that code is left alone
  for more lines each time (`S9xIdleLoopWork`). Where there was a wait is
  kept (`S9xIdleLoopKeep`) and looked at in every line; the search for
  others is only made in some. These places are hints: any of them can be
  wrong, and a state that is loaded does not clear them.
- The ROM `tools/gen_framehash_rom.c` writes waits all three ways the
  core collapses. Its digests are one test. The other is the random
  loops of `tools/gen_event_rom.c`, with `waits` and with `loops`, against
  a build that never sets `IDLE_PROBE_FLAG`. Faults here have been as rare
  as one program in 50,000: run that many, with `tools/event_fuzz.c`.

## The render thread

- **It has to be given work while the CPU still has some.** The frame is
  due when its last line is done, so `S9xRenderAhead` hands over every
  `S9X_RT_LINES` lines. A span that only ends on a register write is the
  whole frame at the moment it is wanted.
- **Neither side parks inside a frame.** A park and a wake take longer
  than drawing a span. The renderer parks once, between frames.
  Only when waits keep running out, because the two have to share a core, do
  both park early for a while (`S9X_RT_MISSES`). Time it with something else
  running as well, and with `taskset -c 0`.
- **What the two threads write lives on different cache lines**
  (`S9X_CACHE_PAD`, `render_sync`). A global the renderer writes next to
  one the CPU reads costs more than the thread gains.
- **Memory the renderer uses is touched on the renderer**, the depth
  buffer clear included: it goes with the frame's first span.
- **Finer SuperFX tiles are drawn on it too.** The ones VRAM has are not
  written to again and only let go of by a transfer, which waits for the
  renderer first.
- **A span carries or owns what it is drawn from.** The renderer reads no
  `PPU`, `IPPU` or `FillRAM` that the CPU can change; run the thread
  sanitizer with `--option snes9x_2010_threaded_ppu=enabled`.
- **Time it with `framehash --bench` by the wall figure.** The CPU figure
  adds both threads together.

## The GPU renderer

- **One front end, and a device for each API.** `rhi/rhi.c` packs a frame,
  `rhi/shaders/src/ppu.inc` makes a pixel of it, and a device (`rhi.h`) only
  has the API's part. What another device needs of the PPU is in the first
  two already.
- **The GPU draws all that the PPU can show**: every mode, hires, both fields.
  The software renderer only has a span, and its lines go along as pixels, if
  VRAM has changed for 1 MB in the frame.
- **GPU Resolution is the one resolution.** The SuperFX's finer tiles
  (`S9xFxHiresTile`) go along with a frame and the shader draws from them;
  `RHI_SUPERFX=1` of `tools/rhi_test.c` compares that with the software
  renderer's at 2x and 4x. An option that only one of them has is hidden with
  the other, see `update_option_visibility`.
- **None of the shortcuts for single games** (`PPU.RenderSub`, `FullClipping`,
  `SFXSpeedupHack`, `Settings.SupportHiRes`) is the GPU's. Turn them off to
  compare such a game with it.
- **At 1x the picture is the software renderer's, to the bit.** Run
  `tools/rhi_test.c` on games and on the ROMs of `tools/gen_event_rom.c`, with
  the validation layers too. Where the two differ, find out what the hardware
  does: it can be the software renderer that is wrong.
- **Nothing reads back.** What a game can read, the sprite flags and the
  state, is the CPU's work in either case.
- **Shaders ship as bytecode**, SPIR-V, DXIL and DXBC, made by
  `tools/shaders_regen.sh` with rslc. No shader compiler is linked or run, and
  GLSL and headers go in together.
- **The PPU is in `ppu.inc` alone**, for a compute shader (Vulkan, Direct3D 12)
  and a pixel shader (Direct3D 11) that each only say how a word is read.
- **A function of the shader is called from one place**, in a loop if need be.
  DXIL has no functions: each call is another copy of all that is below it.
- **Direct3D can be tried without Windows**: `tools/rhi_test.c` built with
  MinGW, in Wine, with the DLLs of vkd3d-proton (12) and DXVK (11) next to it. `dxv` of DirectXShaderCompiler says whether Windows takes the DXIL.
- **A frame is written once, where the GPU reads it**, and never read there.
  No frame waits for the GPU: with no slot free it is left out.
- **Whatever writes VRAM sets `S9xMode7Stale` to `S9X_STALE`**, for a new copy
  of that KB to go along with the next span.
- **A half pixel of hires that is the other screen's has the colour math of the
  main pixel before it.** Mosaic has the first field's lines in both, and only
  modes 5 and 6 have other lines of a background in each (`S9xTwoFields`).

## SuperFX and the bus

- **RON and RAN stop an access, not the SuperFX.** While the SNES has the ROM
  or the RAM, `S9xSuperFXExec` goes on up to the first instruction that needs
  it and tries again next line. Dirt Racer queues commands for a SuperFX that
  runs all the time, a byte at a time with RAN off, and reads past the end of
  its queue without this.
- What is in the 512 bytes of the cache counts as loaded.

## SuperFX polygon resolution

- **The game sees nothing of it.** `src/fxhires.c` keeps a finer drawing next
  to GSU RAM; no register, cycle, byte of memory or state differs with the
  option on. Off, all it costs is testing `S9xFxHiresOn` a few times a span,
  a DMA and a GSU run - nothing in an opcode.
- **A finer tile is only as good as the native one it carries** (`fh.key`).
  It is used when that is byte for byte what memory holds, at each step: PLOT,
  DMA, drawing. Nothing has to be told of writes that go around it.
- **Tiles are lent, not copied**: RAM, VRAM and the last state hold numbers of
  counted tiles, and only one drawn into while someone else has it is copied.
- **The loops are recognised by their code**, one for polygons and two for
  lines, which Star Fox, Star Fox 2, Stunt Race FX and Vortex share; no game
  is named and no address. Another engine is another pattern with another
  `fh_line`.
- **Winter Gold marks edges first and fills afterwards**, in a buffer of its
  own. The edges are noted at each SBK that marks one (`S9xFxHiresMark`) and
  the line is done again from them at the fill's first PLOT, if together they
  give what is in the buffer. They go along with a state, as the buffer does.
- **Dirt Racer goes down each edge into a table first**, two bytes a line, or
  twelve with the place in the texture if it has one (`fh_side`,
  `fh_corner`). What is written is rounded, but the registers have the rest
  at that moment, and it is noted there (`S9xFxHiresSide`,
  `S9xFxHiresCorner`). A line with no whole pixel has no PLOT, so it is drawn
  with the line next to it; without those there are gaps between polygons
  that share an edge. One with no whole pixel at all is done on its own
  (`fh_thin_polygon`). There can be older rows in the table: a polygon is
  known by its number, and one with four corners is two with an edge in common.
- **Its other loops** are in `fh_loops`: discs, whose size and line follow
  from where in ROM the width comes from, wheels (discs with a picture that
  turns) and pictures that are made larger or smaller. None of them may take
  more of a picture than the console does, as the next one is right beside it.
- **Doom's walls are strips two pixels wide**, in lists in GSU RAM that are
  whole when the first wall is drawn, and so is the one of the floors,
  ceilings and sky (`fh_read_planes`). All of a third of the screen is made
  from them at that point, and its PLOTs only fetch it (`fh_strip_plot`), so
  what the game draws in front stays in front. The game's record of each wall
  (`struct fh_segment`) says which strips it has, and gives the column of the
  texture for any finer pixel by its angle and distance. The step up a strip
  is only as exact as the game's, as that is where its floors end. An end is where a line of the texture is
  if one stays within the native pixels, or else a straight line that does,
  and so is where two floors meet. Their dither is by the finer pixel.
  Monsters and items are pictures in ROM that each have a record too, and go
  on top. All of it is one layer, and as the walls and floors fetch every
  pixel an object's outline is not bound to the pixels that it has itself.
  The lists are the game's: a loaded state makes the walls again from them.
- **A line takes nothing but registers.** Its error term says how far the
  pixel being plotted is from the true line, up to a pixel and a half with
  the way the loop rounds, so there is nothing to keep between PLOTs.
- **A line that is made of the same as in the last picture stays**
  (`fh_sum_lines`), as the games draw fewer pictures than are shown. What can
  change how one looks has to be in that sum. A tile is in it by its number
  (`fh.born`): one that is in VRAM is not written to, a copy is.
- What is behind the polygons comes from drawing the span again without their
  layer, so sprites, windows and colour math need no second implementation.

## Undefined behaviour

A sanitizer report is a bug, not noise. A read one past the end of the
sprite list, the value of which was never used, let GCC delete the
32-sprite limit and draw thousands of sprites on a full line. The core
runs clean under `-fsanitize=address,undefined`; keep it that way, and
check bounds before the access rather than after it.

## SIMD above the baseline

- **The build does not require more than SSE2.** A renderer for a newer
  set is compiled with a target attribute and put into the dispatch
  arrays by `S9xInstallTileRenderers` when `cpu_features_get()` reports
  it. No per-tile test, no `-m` flag in a makefile.
- **A tier has to measure faster than the one below it**, renderer by
  renderer. Wider is not faster by itself: a 1x1 row is eight pixels, and
  drawing two at a time under AVX2 loses to SSE4.1 one at a time.

- **A line of Mode 7 is kept until one is not the same** (`tile_mode7_run`):
  with a picture that is stretched, half of them are. What a line depends
  on has to be in that comparison.
- **A line of Mode 7 that is turned comes from the map laid out as a
  picture** (`Mode7Image`), as much of it as lines have been to. Making
  that costs more than it saves if VRAM changes too soon, so it is
  counted (`tile_mode7_image`). Time it both ways after a change: with
  VRAM as it is, and with a write to it in each frame.

## Sound

- **A write of what a register of the DSP has already is no write**
  (`dsp_stay`). Nearly all that sound drivers write is that, and each
  would cut what the DSP does at once. `DSP_OWN` has the registers for
  which it does not hold. The samples up to then are counted all the same:
  the DSP reads RAM as it was at that time.
- **`dsp_run` works on whole samples.** Nothing outside it runs in between,
  so what a voice passes on is kept in locals and only written back at the
  end, where save states look for it. The order of its RAM reads and
  writes is the hardware's and has to stay: echo can lie over samples.
- **A silent voice owes its samples.** It notes the BRR bytes it passes and
  `dsp_settle_brr` decodes what is still of use when it is heard again.
  Anything new that reads a voice's buffer has to settle it first.

## Save states

- `snapshot.c` reads and writes the frontend's buffer directly, with no
  allocation: run-ahead and rewind do both every frame. Loading checks the
  whole state before it changes anything.
- SRAM goes in up to `Memory.SRAMReach`, which `SRAMReach` in `memmap.c`
  works out from the memory map and the chips. A new map or chip that
  gets at SRAM in a way of its own has to be added there. Older states
  hold all 512 KB and still load.
- A fast load keeps decoded tiles whose VRAM is the same. Anything else that
  gets cached from the state has to be dropped in `S9xResetPPUFast`.
- Every index and length a state restores is made safe after loading, as in
  `S9xPPUPostLoadState` and `S9xDSPPostLoadState`. A new field that indexes
  something goes there too. What the cartridge decides, as the timing of a
  scanline, is not taken from the state at all.
- Whatever outlives a frame and is not in the state still has the value of the
  frames that were run ahead. What can be worked out again is dropped after
  loading (`HDMAMemPointers`), and the rest is saved: a flag or two fit in
  `FillRAM` in the place of a register that can only be read, which keeps
  states good in both directions (`IPPU.VRAMReadBuffer`).
- What is dropped and worked out again has to come out as it does in a run
  that goes on, so whatever changes what it was worked out from drops it as
  well. `CPU.MemSpeed` looks like such a value and is not: it is that of the
  last jump, so it is taken from the state.
- `S9xReset` is power-on: a game after another has to start as in a fresh
  core, or two sides of a netplay session do not. What a new field is before
  the first game it also has to be set to there. `PPU` holds a few options
  as well, so it is not cleared as a whole.
- The makefile does not track headers: `make clean` after changing one.

## Tests

- `tools/framehash.c` - a headless host that prints digests of the
  frames and audio the core emits. Run it on the ROM
  `tools/gen_framehash_rom.c` writes, with the build before and after a
  change: the two outputs must be identical.
- `sh tools/feature-macro-check.sh` - every source the packaging builds
  compiles under each strict feature profile with no implicit
  declaration.
- `tools/gen_framehash_rom.c` with `--blank-header` after the file name -
  the same ROM with no cartridge header. It has to load and give the same
  digests.
- `tools/gen_framehash_rom.c` with `--hdma-wait` after the file name - waits
  on a byte that HDMA changes and on H-blank, with the dot each one ended
  on as the backdrop. Run it after any change to the idle loops: the other
  ROMs do not notice a trip that is kept too long.
- `tools/sprite_limit_test.c` - a full line draws its 32 sprites and
  stops. Build it at `-O2`: what it guards against is a loop the
  optimiser may take the limit out of.
- `tools/tile_tier_test.c` - the hires and 1x1 backdrops against a pixel at a
  time, on SSE2 and NEON, and every tile renderer picked at run time
  (SSSE3, SSE4.1, AVX2, AVX-512) against the SSE2 one it replaces, on
  random tiles. Run it on a CPU that has them all; it says which it could
  not run. `-DTILE_SIMD_MAX=0` to `4` builds a core that stops at a
  lower tier, for `framehash`.
- `tools/dsp_run_test.c` - the S-DSP on random registers, samples and echo
  buffers, in every interpolation mode, against the digests of the same
  DSP run clock by clock. Games use a small part of what it can do; run
  this after any change to the DSP, and once with SIMD off.
- `tools/dsp_state_test.c` - the DSP-1 to DSP-4 on random commands and random
  states. Build it with AddressSanitizer and UBSan: any byte sent to a chip
  and any value in a state has to stay inside its buffers.
- `tools/state_test.c` - save states that are cut short or damaged are
  refused and leave the game as it was, and a run-ahead loop shows what
  plain running shows. Run it against an AddressSanitizer build of the
  core too.
  With a number after the ROM it also loads that many states with random
  bytes changed and runs on from each. Do that with the sanitizer build, and
  on a ROM of each chip, after a change to what a state holds.
  Run it on the ROM `tools/gen_framehash_rom.c` writes with `--states` too,
  whose frames end where the most is under way.
  Options can follow, as `snes9x_2010_superfx_timing=hardware` on a SuperFX
  game: some of what a state holds is only used with one.
- `tools/event_fuzz.c` - the programs of `tools/gen_event_rom.c` by the
  thousand, in two builds side by side. With `load` or `fast` the second one
  loads the state of the first every few frames and has to go on the same.
  Run that, 10,000 programs of each kind, after a change to what a state
  holds or to what is worked out from it.
- `tools/frame_test.c` - every `retro_run` shows one frame, writes all of it,
  and nothing past the end of the buffer the frontend lent.
  Takes core options too: run it over the Mode 7 hires ones and the pseudo
  hires blend after a change to rendering, and once with `no-read`.
- `tools/fxwait_test.c` - random SuperFX loops, run with and without
  `fx_skipWait`, have to leave the same registers and RAM, and which opcodes
  wait for the ROM or the RAM is compared with what each does. For a change to
  what an instruction does, to `fx_onlyReads` or to `fx_waitsForBus`.
- `tools/fxhires_test.c` - the SuperFX polygons, walls, floors and objects at 2x and 4x against the same
  scene filled at that size, through flips, clipping, clears, writes from
  elsewhere and run-ahead. It includes the source and needs no ROM.
- `sh tools/no-libm-check.sh` - no source of the core calls a libm
  function. The core is linked without libm; such a call links where the
  compiler expands it inline and leaves an undefined symbol where it
  does not.
- `tools/vram_read_test.c` - random reads and writes of VRAM by the CPU and by
  DMA, against a model of the word that the PPU reads ahead.
- `tools/spc_wait_test.c` - random sound programs, with the SPC700 and the DSP
  left behind until they are needed and without.
- `tools/dsp1_test.c` - runs a generated DSP-1 ROM through every DSP-1
  maths command and checks the results against the known digest. Run it
  against a normal build and a UBSan build of the core (see its header):
  both must pass.
- `tools/dsp4_test.c` - the same for the DSP-4: every Top Gear 3000
  command, including projections longer than the output buffer. Run it
  against a normal and a UBSan build too.
