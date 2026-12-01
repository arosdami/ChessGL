#include "rajz.h"
#include "config.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"

// konstansok - beégetett lebegőpontos literálok helyett
enum {
    OGL_FO       = 3,
    OGL_AL       = 3,
    ATTR_POS     = 0,
    ATTR_UV      = 1,
    ATTR_SZIN    = 2,
    POS_DIM      = 2,
    UV_DIM       = 2,
    SZIN_DIM     = 3,
    RGBA_DB      = 4,
    MAT4_DIM     = 4,
    COL_X        = 0,
    COL_Y        = 1,
    COL_Z        = 2,
    COL_W        = 3,
    NDC_EGY      = 1,
    NDC_HOSSZ    = 2,
    ALFA_MAX     = 1,
    UV_MIN       = 0,
    UV_MAX       = 1,
    FELEZO       = 2,
    LOG_MAX      = 512,
    MAX_CSUCS    = 8192,
    MAX_SZELET   = 128,
    QUAD_CSUCS   = 6,
    TRI_CSUCS    = 3,
    MIN_ABLAK    = 1,
    FONT_W       = 5,
    FONT_H       = 7,
    FONT_LEP     = 6,
    ASCII_MIN    = 32,
    ASCII_MAX    = 126,
    FONT_DB      = 96
};

static const SzinRGB TEX_FEHER = {UV_MAX, UV_MAX, UV_MAX};

typedef struct {
    float x, y;
    float u, v;
    float r, g, b;
} Vertex;

typedef struct {
    GLFWwindow  *ablak;
    unsigned int prog;
    unsigned int vao;
    unsigned int vbo;
    int          u_proj;
    int          u_tex;
    int          u_hasznal_tex;
    int          u_kormaszk;
    bool         teljes;
    int          ex, ey, ew, eh;
} Rajz;

static Rajz r;

// 5x7 ASCII bitmap tabla (0x20..0x7F) - https://martinthomson.github.io/asciitable/
static const unsigned char FONT[FONT_DB][FONT_W] = {
    {0x00,0x00,0x00,0x00,0x00},{0x00,0x00,0x5F,0x00,0x00},{0x00,0x07,0x00,0x07,0x00},
    {0x14,0x7F,0x14,0x7F,0x14},{0x24,0x2A,0x7F,0x2A,0x12},{0x23,0x13,0x08,0x64,0x62},
    {0x36,0x49,0x55,0x22,0x50},{0x00,0x05,0x03,0x00,0x00},{0x00,0x1C,0x22,0x41,0x00},
    {0x00,0x41,0x22,0x1C,0x00},{0x14,0x08,0x3E,0x08,0x14},{0x08,0x08,0x3E,0x08,0x08},
    {0x00,0x50,0x30,0x00,0x00},{0x08,0x08,0x08,0x08,0x08},{0x00,0x60,0x60,0x00,0x00},
    {0x20,0x10,0x08,0x04,0x02},{0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},
    {0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4B,0x31},{0x18,0x14,0x12,0x7F,0x10},
    {0x27,0x45,0x45,0x45,0x39},{0x3C,0x4A,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1E},{0x00,0x36,0x36,0x00,0x00},
    {0x00,0x56,0x36,0x00,0x00},{0x08,0x14,0x22,0x41,0x00},{0x14,0x14,0x14,0x14,0x14},
    {0x00,0x41,0x22,0x14,0x08},{0x02,0x01,0x51,0x09,0x06},{0x32,0x49,0x79,0x41,0x3E},
    {0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},
    {0x3E,0x41,0x49,0x49,0x7A},{0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},
    {0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},{0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x0C,0x02,0x7F},{0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},
    {0x1F,0x20,0x40,0x20,0x1F},{0x3F,0x40,0x38,0x40,0x3F},{0x63,0x14,0x08,0x14,0x63},
    {0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},{0x00,0x7F,0x41,0x41,0x00},
    {0x02,0x04,0x08,0x10,0x20},{0x00,0x41,0x41,0x7F,0x00},{0x04,0x02,0x01,0x02,0x04},
    {0x40,0x40,0x40,0x40,0x40},{0x00,0x01,0x02,0x04,0x00},{0x20,0x54,0x54,0x54,0x78},
    {0x7F,0x48,0x44,0x44,0x38},{0x38,0x44,0x44,0x44,0x20},{0x38,0x44,0x44,0x48,0x7F},
    {0x38,0x54,0x54,0x54,0x18},{0x08,0x7E,0x09,0x01,0x02},{0x0C,0x52,0x52,0x52,0x3E},
    {0x7F,0x08,0x04,0x04,0x78},{0x00,0x44,0x7D,0x40,0x00},{0x20,0x40,0x44,0x3D,0x00},
    {0x7F,0x10,0x28,0x44,0x00},{0x00,0x41,0x7F,0x40,0x00},{0x7C,0x04,0x18,0x04,0x78},
    {0x7C,0x08,0x04,0x04,0x78},{0x38,0x44,0x44,0x44,0x38},{0x7C,0x14,0x14,0x14,0x08},
    {0x08,0x14,0x14,0x18,0x7C},{0x7C,0x08,0x04,0x04,0x08},{0x48,0x54,0x54,0x54,0x20},
    {0x04,0x3F,0x44,0x40,0x20},{0x3C,0x40,0x40,0x20,0x7C},{0x1C,0x20,0x40,0x20,0x1C},
    {0x3C,0x40,0x30,0x40,0x3C},{0x44,0x28,0x10,0x28,0x44},{0x0C,0x50,0x50,0x50,0x3C},
    {0x44,0x64,0x54,0x4C,0x44},{0x00,0x08,0x36,0x41,0x00},{0x00,0x00,0x7F,0x00,0x00},
    {0x00,0x41,0x36,0x08,0x00},{0x08,0x04,0x08,0x10,0x08},{0x00,0x00,0x00,0x00,0x00},
};

// C11 6.7.9 (designated init) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static Vertex szines_csucs(float x, float y, SzinRGB sz) {
    Vertex v = {.x = x, .y = y, .r = sz.r, .g = sz.g, .b = sz.b};
    return v;
}

static Vertex tex_csucs(float x, float y, float u, float v) {
    Vertex c = {
        .x = x, .y = y, .u = u, .v = v,
        .r = TEX_FEHER.r, .g = TEX_FEHER.g, .b = TEX_FEHER.b
    };
    return c;
}

static void csucsok_kuld(const Vertex *adat, int db) {
    glBindVertexArray(r.vao);
    glBindBuffer(GL_ARRAY_BUFFER, r.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, (GLsizeiptr)((size_t)db * sizeof(Vertex)), adat);
    glDrawArrays(GL_TRIANGLES, 0, db);
}

static void szines_quad(Vertex *cel, float x, float y, float w, float h, SzinRGB sz) {
    cel[0] = szines_csucs(x,     y,     sz);
    cel[1] = szines_csucs(x + w, y,     sz);
    cel[2] = szines_csucs(x + w, y + h, sz);
    cel[3] = szines_csucs(x,     y,     sz);
    cel[4] = szines_csucs(x + w, y + h, sz);
    cel[5] = szines_csucs(x,     y + h, sz);
}

static void tex_quad(Vertex *cel, float x, float y, float w, float h,
                     float u0, float v0, float u1, float v1) {
    cel[0] = tex_csucs(x,     y,     u0, v0);
    cel[1] = tex_csucs(x + w, y,     u1, v0);
    cel[2] = tex_csucs(x + w, y + h, u1, v1);
    cel[3] = tex_csucs(x,     y,     u0, v0);
    cel[4] = tex_csucs(x + w, y + h, u1, v1);
    cel[5] = tex_csucs(x,     y + h, u0, v1);
}

// C11 7.21.5.3 (fopen), 7.21.9.2 (fseek), 7.21.8.1 (fread), 7.22.3.4 (malloc/free) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static unsigned int shader_betolt(const char *ut, GLenum tipus) {
    FILE *f = fopen(ut, "rb");
    if (!f) {
        fprintf(stderr, "Nem talalhato: %s\n", ut);
        return 0;
    }

    fseek(f, 0, SEEK_END);
    long hossz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (hossz <= 0) {
        fclose(f);
        return 0;
    }

    char *src = malloc((size_t)hossz + 1);
    if (!src) {
        fclose(f);
        return 0;
    }

    size_t n = fread(src, 1, (size_t)hossz, f);
    src[n] = '\0';
    fclose(f);

    unsigned int sh = glCreateShader(tipus);
    const char *ptr = src;
    glShaderSource(sh, 1, &ptr, NULL);
    glCompileShader(sh);
    free(src);

    int ok = 0;
    glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[LOG_MAX];
        glGetShaderInfoLog(sh, LOG_MAX, NULL, log);
        fprintf(stderr, "Shader hiba (%s):\n%s\n", ut, log);
        glDeleteShader(sh);
        return 0;
    }
    return sh;
}

static bool shader_init(const char *vs_ut, const char *fs_ut) {
    unsigned int vs = shader_betolt(vs_ut, GL_VERTEX_SHADER);
    unsigned int fs = shader_betolt(fs_ut, GL_FRAGMENT_SHADER);
    if (!vs || !fs) {
        glDeleteShader(vs);
        glDeleteShader(fs);
        return false;
    }

    unsigned int p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glLinkProgram(p);
    glDeleteShader(vs);
    glDeleteShader(fs);

    int ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[LOG_MAX];
        glGetProgramInfoLog(p, LOG_MAX, NULL, log);
        fprintf(stderr, "Linkelesi hiba:\n%s\n", log);
        glDeleteProgram(p);
        return false;
    }

    r.prog          = p;
    r.u_proj        = glGetUniformLocation(p, "projection");
    r.u_tex         = glGetUniformLocation(p, "textura");
    r.u_hasznal_tex = glGetUniformLocation(p, "hasznal_tex");
    r.u_kormaszk    = glGetUniformLocation(p, "kormaszk");
    return true;
}

static void ikon_beallit(void) {
    int w = 0, h = 0, ch = 0;
    unsigned char *px = stbi_load(cfg.tex_ikon, &w, &h, &ch, RGBA_DB);
    if (!px) return;

    GLFWimage ikon = {.width = w, .height = h, .pixels = px};
    glfwSetWindowIcon(r.ablak, 1, &ikon);
    stbi_image_free(px);
}

bool rajz_init(void) {
    if (!glfwInit()) return false;

    r.ew = cfg.szel;
    r.eh = cfg.mag;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OGL_FO);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OGL_AL);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    r.ablak = glfwCreateWindow(cfg.szel, cfg.mag, cfg.cim, NULL, NULL);
    if (!r.ablak) {
        glfwTerminate();
        return false;
    }

    glfwGetWindowPos(r.ablak, &r.ex, &r.ey);
    glfwMakeContextCurrent(r.ablak);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        rajz_bezar();
        return false;
    }

    ikon_beallit();

    if (!shader_init(cfg.vs, cfg.fs)) {
        rajz_bezar();
        return false;
    }

    glGenVertexArrays(1, &r.vao);
    glGenBuffers(1, &r.vbo);
    glBindVertexArray(r.vao);
    glBindBuffer(GL_ARRAY_BUFFER, r.vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(MAX_CSUCS * sizeof(Vertex)),
                 NULL, GL_DYNAMIC_DRAW);

    // C11 7.19 (offsetof), 6.5.3.4 (sizeof) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
    glVertexAttribPointer(ATTR_POS, POS_DIM, GL_FLOAT, GL_FALSE,
                          sizeof(Vertex), (const void *)offsetof(Vertex, x));
    glEnableVertexAttribArray(ATTR_POS);

    glVertexAttribPointer(ATTR_UV, UV_DIM, GL_FLOAT, GL_FALSE,
                          sizeof(Vertex), (const void *)offsetof(Vertex, u));
    glEnableVertexAttribArray(ATTR_UV);

    glVertexAttribPointer(ATTR_SZIN, SZIN_DIM, GL_FLOAT, GL_FALSE,
                          sizeof(Vertex), (const void *)offsetof(Vertex, r));
    glEnableVertexAttribArray(ATTR_SZIN);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    rajz_meret(cfg.szel, cfg.mag);
    return true;
}

void rajz_bezar(void) {
    if (r.vbo)   glDeleteBuffers(1, &r.vbo);
    if (r.vao)   glDeleteVertexArrays(1, &r.vao);
    if (r.prog)  glDeleteProgram(r.prog);
    if (r.ablak) glfwDestroyWindow(r.ablak);

    memset(&r, 0, sizeof(r));
    glfwTerminate();
}

bool rajz_bezarva(void) {
    return glfwWindowShouldClose(r.ablak) != 0;
}

void rajz_frissit(void) {
    glfwSwapBuffers(r.ablak);
    glfwPollEvents();
}

void rajz_torol(SzinRGB szin) {
    glClearColor(szin.r, szin.g, szin.b, ALFA_MAX);
    glClear(GL_COLOR_BUFFER_BIT);
}

void rajz_meret(int szel, int mag) {
    if (szel < MIN_ABLAK) szel = MIN_ABLAK;
    if (mag  < MIN_ABLAK) mag  = MIN_ABLAK;
    glViewport(0, 0, szel, mag);

    /* 2D ortografikus projekcio: pixel [0..szel, 0..mag] -> NDC [-1..1] */
    float proj[MAT4_DIM][MAT4_DIM] = {{0}};
    proj[COL_X][COL_X] =  (float)NDC_HOSSZ / (float)szel;
    proj[COL_Y][COL_Y] = -(float)NDC_HOSSZ / (float)mag;
    proj[COL_Z][COL_Z] = -(float)NDC_EGY;
    proj[COL_W][COL_X] = -(float)NDC_EGY;
    proj[COL_W][COL_Y] =  (float)NDC_EGY;
    proj[COL_W][COL_W] =  (float)NDC_EGY;

    glUseProgram(r.prog);
    glUniformMatrix4fv(r.u_proj, 1, GL_FALSE, &proj[0][0]);
}

void rajz_negyzet(float x, float y, float w, float h, SzinRGB szin) {
    glUseProgram(r.prog);
    glUniform1i(r.u_hasznal_tex, GL_FALSE);

    Vertex q[QUAD_CSUCS];
    szines_quad(q, x, y, w, h, szin);
    csucsok_kuld(q, QUAD_CSUCS);
}

// C11 7.12.4.1 (acosf), 7.12.4.5 (cosf), 7.12.4.6 (sinf) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
void rajz_kor(float cx, float cy, float sugar, SzinRGB szin) {
    glUseProgram(r.prog);
    glUniform1i(r.u_hasznal_tex, GL_FALSE);

    int n = cfg.kor_db;
    if (n < TRI_CSUCS)  n = TRI_CSUCS;
    if (n > MAX_SZELET) n = MAX_SZELET;

    Vertex csucsok[MAX_SZELET * TRI_CSUCS];
    float pi = acosf(-(float)NDC_EGY);
    float lepes = (pi + pi) / (float)n;
    int db = 0;

    for (int k = 0; k < n; k++) {
        float a1 = (float)k * lepes;
        float a2 = a1 + lepes;

        csucsok[db++] = szines_csucs(cx, cy, szin);
        csucsok[db++] = szines_csucs(cx + cosf(a1) * sugar, cy + sinf(a1) * sugar, szin);
        csucsok[db++] = szines_csucs(cx + cosf(a2) * sugar, cy + sinf(a2) * sugar, szin);
    }
    csucsok_kuld(csucsok, db);
}

void rajz_haromszog(float x1, float y1, float x2, float y2,
                    float x3, float y3, SzinRGB szin) {
    glUseProgram(r.prog);
    glUniform1i(r.u_hasznal_tex, GL_FALSE);

    Vertex t[TRI_CSUCS] = {
        szines_csucs(x1, y1, szin),
        szines_csucs(x2, y2, szin),
        szines_csucs(x3, y3, szin)
    };
    csucsok_kuld(t, TRI_CSUCS);
}

unsigned int rajz_tex_betolt(const char *ut) {
    int w = 0, h = 0, ch = 0;
    unsigned char *adat = stbi_load(ut, &w, &h, &ch, RGBA_DB);
    if (!adat) {
        fprintf(stderr, "Nem sikerult betolteni: %s\n", ut);
        return 0;
    }

    unsigned int tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, adat);
    stbi_image_free(adat);
    return tex;
}

void rajz_tex(unsigned int tex, float x, float y, float w, float h,
              float u0, float v0, float u1, float v1) {
    glUseProgram(r.prog);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glUniform1i(r.u_tex, 0);
    glUniform1i(r.u_hasznal_tex, GL_TRUE);
    glUniform1i(r.u_kormaszk, GL_FALSE);

    Vertex q[QUAD_CSUCS];
    tex_quad(q, x, y, w, h, u0, v0, u1, v1);
    csucsok_kuld(q, QUAD_CSUCS);

    glUniform1i(r.u_hasznal_tex, GL_FALSE);
}

void rajz_tex_kor(unsigned int tex, float cx, float cy, float sugar) {
    glUseProgram(r.prog);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glUniform1i(r.u_tex, 0);
    glUniform1i(r.u_hasznal_tex, GL_TRUE);
    glUniform1i(r.u_kormaszk, GL_TRUE);

    float atmero = sugar + sugar;
    Vertex q[QUAD_CSUCS];
    tex_quad(q, cx - sugar, cy - sugar, atmero, atmero, UV_MIN, UV_MIN, UV_MAX, UV_MAX);
    csucsok_kuld(q, QUAD_CSUCS);

    glUniform1i(r.u_hasznal_tex, GL_FALSE);
    glUniform1i(r.u_kormaszk, GL_FALSE);
}

// C11 6.2.5p15 (unsigned char), 6.5.7 (1u bit shift) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static void karakter_rajzol(char c, float x, float y, float meret, SzinRGB szin) {
    unsigned char uc = (unsigned char)c;
    if (uc < ASCII_MIN || uc > ASCII_MAX) uc = '?';

    int idx = (int)uc - ASCII_MIN;
    float px = meret / (float)FONT_H;

    Vertex csucsok[FONT_W * FONT_H * QUAD_CSUCS];
    int db = 0;

    for (int o = 0; o < FONT_W; o++) {
        unsigned char bajt = FONT[idx][o];
        for (int s = 0; s < FONT_H; s++) {
            if (bajt & (1u << s)) {
                szines_quad(&csucsok[db], x + (float)o * px, y + (float)s * px, px, px, szin);
                db += QUAD_CSUCS;
            }
        }
    }

    if (db > 0) {
        glUseProgram(r.prog);
        glUniform1i(r.u_hasznal_tex, GL_FALSE);
        csucsok_kuld(csucsok, db);
    }
}

void rajz_szoveg(const char *szoveg, float x, float y, float meret, SzinRGB szin) {
    float px = meret / (float)FONT_H;
    float cx = x;
    while (*szoveg) {
        karakter_rajzol(*szoveg, cx, y, meret, szin);
        cx += (float)FONT_LEP * px;
        szoveg++;
    }
}

float rajz_szoveg_w(const char *szoveg, float meret) {
    float px = meret / (float)FONT_H;
    return (float)strlen(szoveg) * (float)FONT_LEP * px;
}

float rajz_fele(float ertek) {
    return ertek / (float)FELEZO;
}

float rajz_kozep(float kulso, float belso) {
    return rajz_fele(kulso - belso);
}

void rajz_szoveg_kozep(const char *szoveg, float y, float meret, SzinRGB szin) {
    float szel = (float)rajz_szel();
    float w = rajz_szoveg_w(szoveg, meret);
    rajz_szoveg(szoveg, rajz_kozep(szel, w), y, meret, szin);
}

bool rajz_gomb(int gomb) {
    return glfwGetMouseButton(r.ablak, gomb) == GLFW_PRESS;
}

double rajz_eger_x(void) {
    double x = 0, y = 0;
    glfwGetCursorPos(r.ablak, &x, &y);
    return x;
}

double rajz_eger_y(void) {
    double x = 0, y = 0;
    glfwGetCursorPos(r.ablak, &x, &y);
    return y;
}

void rajz_teljes_kep(bool be) {
    if (be == r.teljes) return;

    if (be) {
        glfwGetWindowPos(r.ablak, &r.ex, &r.ey);
        glfwGetWindowSize(r.ablak, &r.ew, &r.eh);

        GLFWmonitor *mon = glfwGetPrimaryMonitor();
        const GLFWvidmode *mod = glfwGetVideoMode(mon);
        glfwSetWindowMonitor(r.ablak, mon, 0, 0, mod->width, mod->height, mod->refreshRate);
        r.teljes = true;
    } else {
        glfwSetWindowMonitor(r.ablak, NULL, r.ex, r.ey, r.ew, r.eh, 0);
        r.teljes = false;
    }

    glfwPollEvents();

    int w = 0, h = 0;
    glfwGetFramebufferSize(r.ablak, &w, &h);
    rajz_meret(w, h);
}

bool rajz_teljes_e(void) {
    return r.teljes;
}

int rajz_szel(void) {
    int w = 0, h = 0;
    glfwGetFramebufferSize(r.ablak, &w, &h);
    return w;
}

int rajz_mag(void) {
    int w = 0, h = 0;
    glfwGetFramebufferSize(r.ablak, &w, &h);
    return h;
}
