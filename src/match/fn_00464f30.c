// MATCH: exact
// Oracle function at virtual address 0x00464f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00680408;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned char DAT_00717ae8;
extern unsigned char DAT_00717aec;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_004073e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_004650b0(void);
int FUN_004653a0(void);

void FUN_00464f30(int param_1)
{
    int pp;
    int mm;
    int jj;
    DAT_00680408 = param_1;
    if (DAT_00680408 == 0) {
        LoadStringA(app_instance, 0x26ca, &text_buffer, 0xff);
        pp = (int)&text_buffer;
        FUN_00405b30(pp, 0x140, 0x8c, 0, FUN_004650b0, FUN_004653a0);
    }
    else if (DAT_00680408 == 2) {
        LoadStringA(app_instance, 0x222f, &text_buffer, 0xff);
        mm = (int)&text_buffer;
        FUN_00405b30(mm, 0x140, 0x8c, 0, FUN_004650b0, FUN_004653a0);
    }
    else if (DAT_00680408 == 1) {
        LoadStringA(app_instance, 0x2775, &text_buffer, 0xff);
        jj = (int)&text_buffer;
        FUN_00405b30(jj, 0x140, 0x8c, 0, FUN_004650b0, FUN_004653a0);
    }
    FUN_00405c90(1);
    FUN_004073e0(0, 0xf, 0x46, 0x6e, 0x14);
    FUN_00405f00(0, &DAT_00717ae8, 0xaa, 0x46, 0, 0x3d, 0, 0, 8);
    FUN_00405f00(0, &DAT_00717aec, 0x96, 0x46, 0, 0x2d, 0, 0, 0x10);
    FUN_00406770(0);
}
