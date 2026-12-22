// MATCH: exact
// Oracle function at virtual address 0x00440140.

extern unsigned char DAT_0069c950;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb89;
extern unsigned char DAT_006e5720;
extern unsigned int DAT_006e5724;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e8ef0;
int FUN_0043e580(void);
int FUN_00448940(int param_1, int param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int memcpy();

void FUN_00440140(char param_1, unsigned char param_2)
{
    if (param_1 != -1) {
        if (param_2 < 0xe) {
            (&DAT_006adb2b)[(unsigned int)param_2 - 2 + DAT_0069c998 * 0xae] = param_1;
        }
        else if (param_2 == 0xe) {
            (&DAT_006adb89)[DAT_0069c998 * 0xae] = param_1;
        }
        memcpy(&DAT_006e5720, &DAT_0069c950, 0x40);
        DAT_006e8ef0 = 10;
        FUN_00448940(0, (int)param_1);
        FUN_0044d6a0(DAT_006e5724, DAT_006e5728, 0xa0, 0x20);
        DAT_006e8ef0 = 0xb;
    }
    FUN_0043e580();
}
