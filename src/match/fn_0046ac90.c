// MATCH: exact
// Oracle function at virtual address 0x0046ac90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern char DAT_00692f70;
extern char DAT_00692fac;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_0071760c;
int FUN_004039a0();
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_0040bd30(char param_1);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00454370(int param_1);
int FUN_004555a0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_00455db0(int param_1);
int FUN_00457b20(int param_1, int param_2);
int FUN_00457ed0(int param_1, int param_2);
int FUN_0045a1d0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004654a0(void);
int FUN_0046af70(int param_1);
int FUN_0046afe0(int param_1);
int FUN_0046d490(int param_1, int param_2);

void FUN_0046ac90(void)
{
    struct {
        int cache8;
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int loop;
        int temp;
    } f;

    FUN_0040bd30(0x5c);
    FUN_004654a0();
    FUN_00455db0(0);
    FUN_00457ed0(4, 0);
    FUN_00457b20(4, 0);
    FUN_0046afe0(0);
    FUN_0046af70(0);
    FUN_0046d490(0xffffffff, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3aca, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache1, 0x179, 0x1c, 0);
    LoadStringA(DAT_006f7348, 0x3ac8, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    LoadStringA(DAT_006f7348, 0x3ac8, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache3, 0x1c0 - FUN_00407d40(f.cache2, 0), 0x2b, 0);
    LoadStringA(DAT_006f7348, 0x3ac9, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    LoadStringA(DAT_006f7348, 0x3ac9, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache5, 0x1c0 - FUN_00407d40(f.cache4, 0), 0x9f, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1a18, &DAT_006dace0, 0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache6, 0x1b, 0x137, 0);
    LoadStringA(DAT_006f7348, 0x1a12, &DAT_006dace0, 0xff);
    f.cache7 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache7, 0x139, 0x137, 0);
    LoadStringA(DAT_006f7348, 0x1a19, &DAT_006dace0, 0xff);
    f.cache8 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache8, 0xb7, 0x137, 0);
    FUN_00454370(0);
    FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x15b, 0x19b, 0);
    FUN_004555a0(0x56, 0x3a, 0);
    if (DAT_00645d02 == 6) {
        for (f.loop = 5; f.loop < (DAT_0071760c + 0); f.loop = f.loop + 1) {
            if (*(int *)(&DAT_00692f70 + f.loop * 0x40) == 3) {
                f.temp = *(unsigned int *)(&DAT_00692fac + f.loop * 0x40);
                *(unsigned int *)(&DAT_00692fac + f.loop * 0x40) = 0;
                FUN_0044eb90(f.loop, 4);
                *(unsigned int *)(&DAT_00692fac + f.loop * 0x40) = f.temp;
            }
        }
    }
}
