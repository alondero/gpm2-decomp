// MATCH: exact
// Oracle function at virtual address 0x0043f840.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_00717120;
extern unsigned char DAT_00717124;
extern unsigned char DAT_00717128;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
unsigned char * FUN_004087b0(int param_1);
int FUN_00412760(void);
int FUN_0043fa00(void);
int FUN_0043fad0(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void FUN_0043f840(void)
{
    struct {
        int ff;
        int local_6c;
        char local_68[100];
    } f;

    f.local_6c = 0;
    FUN_00412760();
    LoadStringA(DAT_006f7348, 0x3b32, &DAT_006dace0, 0xff);
    f.ff = (int)&DAT_006dace0;
    sprintf(f.local_68, f.ff, FUN_004087b0(DAT_0069c998));
    FUN_00405b30(f.local_68, 0x158, 0xca, 8, FUN_0043fa00, FUN_0043fad0);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (; f.local_6c < 3; f.local_6c = f.local_6c + 1) {
        switch (f.local_6c) {
        case 0:
            sprintf(f.local_68, &DAT_00717120, *(unsigned int *)(&DAT_006adb24 + DAT_0069c998 * 0xae));
            break;
        case 1:
            sprintf(f.local_68, &DAT_00717124, *(unsigned int *)(&DAT_006adb38 + DAT_0069c998 * 0xae));
            break;
        case 2:
            sprintf(f.local_68, &DAT_00717128, *(unsigned int *)(&DAT_006adb3c + DAT_0069c998 * 0xae));
            break;
        }
        FUN_0046f4f0(0xa5, f.local_6c * 0x19 + 0x3c, 0xf0, f.local_6c * 0x19 + 0x50, 0, 9, f.local_68, 0);
    }
    FUN_00406770(0);
}
