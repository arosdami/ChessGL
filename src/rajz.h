#ifndef RAJZ_H
#define RAJZ_H

#include <stdbool.h>

// C11 6.7.2.1 (struct), 6.7.6.3 (prototipusok) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
typedef struct {
    float r;
    float g;
    float b;
} SzinRGB;

typedef struct {
    float x;
    float y;
    float w;
    float h;
} Teglalap;

bool rajz_init(void);
void rajz_bezar(void);
void rajz_meret(int szel, int mag);
bool rajz_bezarva(void);
void rajz_frissit(void);
void rajz_torol(SzinRGB szin);

void rajz_negyzet(float x, float y, float w, float h, SzinRGB szin);
void rajz_kor(float cx, float cy, float sugar, SzinRGB szin);
void rajz_haromszog(float x1, float y1, float x2, float y2,
                    float x3, float y3, SzinRGB szin);

void  rajz_szoveg(const char *szoveg, float x, float y, float meret, SzinRGB szin);
float rajz_szoveg_w(const char *szoveg, float meret);
void  rajz_szoveg_kozep(const char *szoveg, float y, float meret, SzinRGB szin);
float rajz_kozep(float kulso, float belso);
float rajz_fele(float ertek);

bool   rajz_gomb(int gomb);
double rajz_eger_x(void);
double rajz_eger_y(void);

void rajz_teljes_kep(bool be);
bool rajz_teljes_e(void);
int  rajz_szel(void);
int  rajz_mag(void);

unsigned int rajz_tex_betolt(const char *ut);
void rajz_tex(unsigned int tex, float x, float y, float w, float h,
              float u0, float v0, float u1, float v1);
void rajz_tex_kor(unsigned int tex, float cx, float cy, float sugar);

#endif
