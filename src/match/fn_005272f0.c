// MATCH: exact
// Oracle function at virtual address 0x005272f0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memcpy
#undef strcpy
#undef strlen

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_0058abe0;
extern int DAT_00638ba8;
extern char DAT_00661140;
extern char DAT_0066d270;
extern int DAT_0066d3ac;
extern short DAT_0066d40a;
extern int DAT_00695f00;
int FUN_004f81f0(int param_1);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00513da0(void);
int FUN_005274b0(void);
unsigned int FUN_00528050(void);
int memcpy();
int strcpy();
int strlen();

void FUN_005272f0(void)
{
    struct frame {
        int local_228;
        int local_224;
        unsigned char local_220;
        char local_21f [523];
        size_t local_14;
        char *local_10;
        int local_c;
        int local_8;
    } f;

    f.local_8 = FUN_00528050();
    if (((f.local_8 == 0) || (DAT_0066d40a == 0))) goto function_end;
    if ((((int)DAT_00695f00 == (int)FUN_00513da0) || ((int)DAT_0058abe0 == (int)FUN_00513da0))) goto function_end;
    {
        if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
            for (f.local_c = 1; f.local_c < ((int)DAT_0057b2ea + (int)sizeof(char) - 1); f.local_c = f.local_c + 1) {
                f.local_224 = 0;
                f.local_14 = 0xc;
                f.local_10 = f.local_21f;
                f.local_228 = 0;
                f.local_220 = (unsigned char)f.local_8;
                for (f.local_224 = 0; f.local_224 < (int)(unsigned int)f.local_220; f.local_224 = f.local_224 + 1) {
                    if (*(short *)(*(int *)(&DAT_0066d270 + f.local_224 * 0xc) * 0x606 + 0x24 + DAT_00638ba8) ==
                        f.local_c) {
                        memcpy(f.local_10, &DAT_0066d270 + f.local_224 * 0xc, f.local_14);
                        f.local_10 = f.local_10 + f.local_14;
                        f.local_228 = f.local_228 + 1;
                    }
                }
                strcpy(f.local_10, &DAT_00661140);
                f.local_10 = f.local_10 + strlen(&DAT_00661140) + 1;
                if (f.local_228 != 0) {
                    FUN_00506c40(0x3c, 0, 0xfd, 0, &f.local_220, (int)f.local_10 - (int)&f.local_220);
                }
            }
        }
        FUN_004f81f0(0);
        DAT_0066d3ac = 0;
        FUN_005274b0();
    }
function_end:
    ;
}
