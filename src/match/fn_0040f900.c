// MATCH: exact
// Oracle function at virtual address 0x0040f900.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
#undef sprintf

extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
extern char s_c__gpm2_work_map_d_dat_00715a00[];
extern char s_c__gpm2_work_new3_allcols_pcx_007159c0[];
extern char s_c__gpm2_work_new3_mapcols_pcx_007159e0[];
unsigned int FUN_00403510(LPCSTR param_1, LPCCH param_2, UINT param_3);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004126e0(void);
int memset();
int sprintf();

void FUN_0040f900(void)
{
    unsigned char tt;
    unsigned int qq;
    int aa;
    unsigned char *gg;
    unsigned char ww [256];
    unsigned char jj [256];
    unsigned char *mm;
    char pp [100];

    gg = DAT_006dd4f4;
    mm = DAT_006b75f0;
    FUN_00411d80(s_c__gpm2_work_new3_allcols_pcx_007159c0, 0);
    FUN_004126e0();
    FUN_00411d80(s_c__gpm2_work_new3_mapcols_pcx_007159e0, 0);
    for (aa = 0; aa < 0xc; aa = aa + 1) {
        memset(ww, 0xe, 0x100);
        memset(jj, 0, 0x100);
        for (qq = 0; qq < 0x280; qq = qq + 1) {
            tt = *mm;
            if (jj[tt] == 0) {
                ww[tt] = *gg;
                jj[tt] = 1;
            }
            mm = mm + 1;
            gg = gg + 1;
        }
        sprintf(pp, s_c__gpm2_work_map_d_dat_00715a00, aa);
        FUN_00403510(pp, ww, 0x100);
    }
}
