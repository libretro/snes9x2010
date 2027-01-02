/* One triangle that has the whole picture in it, from no vertices */
#version 450

void main()
{
    gl_Position = vec4(float(gl_VertexIndex & 1) * 4.0 - 1.0, float(gl_VertexIndex & 2) * 2.0 - 1.0, 0.0, 1.0);
}
