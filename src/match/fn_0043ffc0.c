// MATCH: exact
// Oracle function at virtual address 0x0043ffc0.

extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c9a0;
extern unsigned char DAT_006adb89;
extern unsigned int DAT_00715090;
extern unsigned int _DAT_0069c9a0;
int FUN_00406e20(unsigned char param_1);
int FUN_0043e580(void);
int FUN_0043fe60(unsigned int param_1, int param_2);

void FUN_0043ffc0(void)
{
    unsigned int old;

    switch (DAT_00715090) {
    case 0:
        (&DAT_006adb89)[DAT_0069c998 * 0xae] = DAT_0069c9a0;
    case 1:
        FUN_00406e20(4);
        FUN_0043e580();
        break;
    default:
        old = _DAT_0069c9a0;
        _DAT_0069c9a0 = DAT_00715090 - 2;
        FUN_0043fe60(old, 1);
        FUN_0043fe60(_DAT_0069c9a0, 1);
        break;
    }
}
