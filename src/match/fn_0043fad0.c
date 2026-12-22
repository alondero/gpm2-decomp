// MATCH: exact
// Oracle function at virtual address 0x0043fad0.

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb4c;
extern unsigned char DAT_006dd500;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_00715090;
int FUN_0043e580(void);
int FUN_0046f700(int param_1, int param_2);
int atol();

void FUN_0043fad0(void)
{
    struct {
        int local_c;
        long lVar1;
    } s;

    s.local_c = 0;
    if (DAT_00715090 == -1) {
        FUN_0046f700(2, 4);
    }
    else if (DAT_00715090 == 0) {
        for (; s.local_c < 3; s.local_c = s.local_c + 1) {
            s.lVar1 = atol(&DAT_006dd500 + (s.local_c + 2) * 50);
            switch (s.local_c) {
            case 0:
                *(long *)(&DAT_006adb24 + DAT_0069c998 * 0xae) = s.lVar1;
                *(unsigned int *)(&DAT_006adb4c + DAT_0069c998 * 0xae) =
                    *(unsigned int *)(&DAT_006adb24 + DAT_0069c998 * 0xae);
                *(unsigned int *)(DAT_00713cf0 + 0x2c) = *(unsigned int *)(&DAT_006adb4c + DAT_0069c998 * 0xae);
                *(unsigned int *)(DAT_00713cf0 + 4) = *(unsigned int *)(&DAT_006adb24 + DAT_0069c998 * 0xae);
                break;
            case 1:
                *(long *)(&DAT_006adb38 + DAT_0069c998 * 0xae) = s.lVar1;
                *(long *)(DAT_00713cf0 + 0x18) = s.lVar1;
                break;
            case 2:
                *(long *)(&DAT_006adb3c + DAT_0069c998 * 0xae) = s.lVar1;
                *(long *)(DAT_00713cf0 + 0x1c) = s.lVar1;
                break;
            }
        }
    }
    if ((DAT_00715090 == 0) || (DAT_00715090 == 1)) {
        FUN_0043e580();
    }
}
