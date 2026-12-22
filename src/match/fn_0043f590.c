// MATCH: exact
// Oracle function at virtual address 0x0043f590.

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb40;
extern unsigned char DAT_006adb42;
extern unsigned char DAT_006adb44;
extern unsigned char DAT_006adb46;
extern unsigned char DAT_006adb48;
extern unsigned char DAT_006adb4a;
extern unsigned char DAT_006adb84;
extern unsigned char DAT_006dd500;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_00715090;
int FUN_0043e580(void);
int FUN_0046f700(int param_1, int param_2);
int atoi();

void FUN_0043f590(void)
{
    struct {
        int loop;
        int value;
    } s;

    s.loop = 0;
    if (DAT_00715090 == -1) {
        FUN_0046f700(2, 8);
    }
    else if (DAT_00715090 == 0) {
        for (; s.loop < 7; s.loop = s.loop + 1) {
            s.value = atoi(&DAT_006dd500 + (s.loop + 2) * 5 * 10);
            switch(s.loop) {
            case 0:
                *(unsigned short *)(&DAT_006adb40 + DAT_0069c998 * 0xae) = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x20) = (unsigned short)s.value;
                break;
            case 1:
                *(unsigned short *)(&DAT_006adb42 + DAT_0069c998 * 0xae) = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x22) = (unsigned short)s.value;
                break;
            case 2:
                *(unsigned short *)(&DAT_006adb44 + DAT_0069c998 * 0xae) = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x24) = (unsigned short)s.value;
                break;
            case 3:
                *(unsigned short *)(&DAT_006adb46 + DAT_0069c998 * 0xae) = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x26) = (unsigned short)s.value;
                break;
            case 4:
                *(unsigned short *)(&DAT_006adb48 + DAT_0069c998 * 0xae) = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x28) = (unsigned short)s.value;
                break;
            case 5:
                *(unsigned short *)(&DAT_006adb4a + DAT_0069c998 * 0xae) = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x2a) = (unsigned short)s.value;
                break;
            case 6:
                (&DAT_006adb84)[DAT_0069c998 * 0xae] = (unsigned char)s.value;
                *(unsigned char *)(DAT_00713cf0 + 100) = (unsigned char)s.value;
                break;
            }
        }
        if (((int)(unsigned int)*(unsigned short *)(&DAT_006adb40 + DAT_0069c998 * 0xae) + 0) <
            (int)(unsigned int)*(unsigned short *)(&DAT_006adb42 + DAT_0069c998 * 0xae)) {
            *(unsigned short *)(&DAT_006adb42 + DAT_0069c998 * 0xae) =
                *(unsigned short *)(&DAT_006adb40 + DAT_0069c998 * 0xae);
        }
    }
    if ((DAT_00715090 == 0) || (DAT_00715090 == 1)) {
        FUN_0043e580();
    }
}
