#version 330 core

const vec2 UV_KOZEP = vec2(0.5, 0.5);
const float KOR_R2 = 0.25;
const float ALFA_MIN = 0.02;

in vec2 TexCoord;
in vec3 Szin;

out vec4 FragColor;

uniform sampler2D textura;
uniform bool hasznal_tex;
uniform bool kormaszk;

void main() {
    if (!hasznal_tex) {
        FragColor = vec4(Szin, 1.0);
        return;
    }

    if (kormaszk) {
        vec2 d = TexCoord - UV_KOZEP;
        if (dot(d, d) > KOR_R2) {
            discard;
        }
    }

    vec4 t = texture(textura, TexCoord);
    if (t.a < ALFA_MIN) {
        discard;
    }

    FragColor = t;
}
