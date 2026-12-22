// MATCH: exact
// Oracle function at virtual address 0x0047aad0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069ed20;
extern char DAT_0069edb6;
extern short DAT_006ac454;
extern char DAT_006b2e30;
extern char DAT_006b2e32;
extern char DAT_006b2e34;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern char DAT_00718678;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int sprintf();

void FUN_0047aad0(void)
{
    struct {
        int cache_fallback;
        int post;
        int cache1899;
        int cache1898;
        int cache1897;
        int cache1896;
        int cache1895;
        int cache1894;
        int count;
        int scan;
        int flag;
        int y;
        unsigned int pairs[60];
        int displayed;
        char text[12];
        unsigned int group;
    } f;

    f.count = 0;
    f.displayed = 0;
    f.scan = 0;
    f.group = 0;
    f.y = 0x46;
    LoadStringA(DAT_006f7348, 0x1894, &DAT_006dace0, 0xff);
    f.cache1894 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache1894, 0x14, 0x20, 0, 0xdc);
    FUN_00406de0((&PTR_s_Brazil_0071e800)[DAT_006ac454], 0x14, 0x2e, 0, 100);
    LoadStringA(DAT_006f7348, 0x1895, &DAT_006dace0, 0xff);
    f.cache1895 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache1895, 0x14, 0x3c, 0, 0xdc);
    for (f.scan = 0; f.scan < 0x1a; f.scan = f.scan + 1) {
        if (*(short *)(&DAT_006b2e32 + f.scan * 0x1a) == DAT_006ac454) {
            f.y = f.y + 0xe;
            FUN_00406de0((&PTR_s_Alonso_Oil_0071e380)[*(short *)(&DAT_006b2e30 + f.scan * 0x1a)], 0x14,
                f.y, 0, 0xb);
            if (*(short *)(&DAT_006b2e34 + f.scan * 0x1a) == DAT_006dc7e0) {
                FUN_00406de0(&DAT_00718678, 0xb9, f.y, 0, 0xb);
            }
        }
    }
    LoadStringA(DAT_006f7348, 0x1896, &DAT_006dace0, 0xff);
    f.cache1896 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache1896, 0x14, f.y + 0x1e, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x1897, &DAT_006dace0, 0xff);
    f.cache1897 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache1897, 0x14, f.y + 0x2c, 0, 0xdc);
    FUN_00405530(0x131, DAT_006be744 + 0x32, 0x131, DAT_006be744 + 0xeb, 0xb);
    FUN_00405530(0x132, DAT_006be744 + 0x32, 0x132, DAT_006be744 + 0xeb, 100);
    LoadStringA(DAT_006f7348, 0x1898, &DAT_006dace0, 0xff);
    f.cache1898 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache1898, 0xd7, 0x20, 0, 0xdc);
    for (f.scan = 0; f.scan < 0x1e; f.scan = f.scan + 1) {
        if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + f.scan] != 0xff) {
            f.pairs[f.count * 2] = (unsigned int)(unsigned char)(&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + f.scan];
            f.pairs[f.count * 2 + 1] = (unsigned int)(unsigned char)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + f.scan];
            f.count = f.count + 1;
        }
    }
    if (f.count != 0) {
        f.y = 0x28;
        do {
            f.scan = 0;
            goto scan_test;
        scan_increment:
            f.scan = f.scan + 1;
        scan_test:
            if ((f.scan + 0) < f.count) {
                if (f.displayed < 0xb) {
                    f.flag = 1;
                    if (f.pairs[f.scan * 2 + 1] == f.group) {
                        f.y = f.y + 0xe;
                        FUN_00406de0((&PTR_s_Alonso_Oil_0071e380)
                            [*(short *)(&DAT_006b2e30 + f.pairs[f.scan * 2] * 0x1a)], 0xd7,
                            f.y, 0, 0xb);
                        f.displayed = f.displayed + 1;
                        if (f.flag == 1) {
                            LoadStringA(DAT_006f7348, 0x1899, &DAT_006dace0, 0xff);
                            f.cache1899 = (int)&DAT_006dace0;
                            sprintf(f.text, f.cache1899, f.pairs[f.scan * 2 + 1]);
                            FUN_00406de0(f.text, 0x17c, f.y, 0, 0xb);
                        }
                        else {
                            f.flag = 0;
                        }
                    }
                    goto scan_increment;
                }
            }
        scan_done:
            f.post = f.group;
            f.group = f.group + 1;
        } while (((int)f.post < 0xb) || (++f.displayed < 0xb));
    }
    else {
        LoadStringA(DAT_006f7348, 0x189a, &DAT_006dace0, 0xff);
        f.cache_fallback = (int)&DAT_006dace0;
        FUN_00406de0(f.cache_fallback, 0xeb, 0x32, 0, 0xb);
    }
}
