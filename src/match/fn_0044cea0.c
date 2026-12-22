// MATCH: exact
// Oracle function at virtual address 0x0044cea0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0057b2ea;
extern unsigned char DAT_00589f00;
extern unsigned char DAT_00589f21;
extern unsigned int DAT_0069c8c0;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern char s__s__s__s_00717518[];
int sprintf();

void FUN_0044cea0(void)
{
    char *gg;
    HWND ww;
    int jj;
    int mm;
    char pp[200];

    ww = DAT_0069c8c0;
    SendMessageA(GetDlgItem(ww, 0x3f4), 0x184, 0, 0);
    for (jj = 1; (&DAT_0057b2ea)[0] > jj; jj = jj + 1) {
        LoadStringA(DAT_006f7348, 0x3e95, &DAT_006dace0, 0xff);
        gg = &DAT_006dace0;
        sprintf(pp, s__s__s__s_00717518, &DAT_00589f00 + jj * 0x22 + 4, gg,
            &DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[(unsigned int)(unsigned char)(&DAT_00589f21)[jj * 0x22] * 0xe78] * 0x14
            );
        mm = SendDlgItemMessageA(ww, 0x3f4, 0x180, 0, (LPARAM)pp);
    }
}
