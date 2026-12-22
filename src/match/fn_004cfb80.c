// MATCH: exact
// Oracle function at virtual address 0x004cfb80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca188;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_td_pman2_pcx_007199d0[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411d80(char *param_1, unsigned int param_2);
int sprintf();

void FUN_004cfb80(void)
{
    struct frame {
        int cache_ec;
        int cache_e8;
        int cache_e4;
        int cache_e0;
        int cache_dc;
        int cache_d8;
        int loop;
        int y;
        int x;
        char text [200];
    } f;

    f.x = 0x15e;
    f.y = 0x50;
    f.loop = 0;
    FUN_00411d80(s_td_pman2_pcx_007199d0, 0x34);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[DAT_006dc7e0 * 0xe78]], f.x,
        f.y, 0);
    f.y = f.y + 0x14;
    if ((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == '') {
        LoadStringA(DAT_006f7348, *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) + 0x131,
            &DAT_006e8a00, 0xff);
        f.cache_d8 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1b6e, &DAT_006dace0, 0xff);
        f.cache_dc = (int)&DAT_006dace0;
        sprintf(f.text, f.cache_dc, f.cache_d8);
    }
    else {
        LoadStringA(DAT_006f7348, (unsigned char)(&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] + 0x11f, &DAT_006e8a00,
            0xff);
        f.cache_e0 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1b6e, &DAT_006dace0, 0xff);
        f.cache_e4 = (int)&DAT_006dace0;
        sprintf(f.text, f.cache_e4, f.cache_e0);
    }
    FUN_004039a0(f.text, f.x, f.y, 0);
    if ((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == '') {
        for (; f.loop < 2; f.loop = f.loop + 1) {
            f.y = f.y + 0x10;
            LoadStringA(DAT_006f7348, f.loop + 0x8bb, &DAT_006dace0, 0xff);
            f.cache_e8 = (int)&DAT_006dace0;
            FUN_004039a0((unsigned char *)f.cache_e8, f.x, f.y, 0);
        }
    }
    else {
        for (; f.loop < 5; f.loop = f.loop + 1) {
            f.y = f.y + 0x10;
            LoadStringA(DAT_006f7348, f.loop + 0x8b6, &DAT_006dace0, 0xff);
            f.cache_ec = (int)&DAT_006dace0;
            FUN_004039a0((unsigned char *)f.cache_ec, f.x, f.y, 0);
        }
    }
}
