// MATCH: exact
// Oracle function at virtual address 0x0042be60.

extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb34;
extern unsigned char DAT_006adb40;
int rand();

void FUN_0042be60(void)
{
    struct {
        int local_10;
        int uVar1;
        int local_8;
    } s;

    for (s.local_10 = 0; s.local_10 < 0x1e; s.local_10 = s.local_10 + 1) {
        if (*(unsigned short *)(&DAT_006adb40 + (s.local_10 + 0x30) * 0xae) == 0) {
            s.uVar1 = (int)(char)(&DAT_006adb34)[(s.local_10 + 0x30) * 0xae];
            for (s.local_8 = 0; s.local_8 < 0xc; s.local_8 = s.local_8 + 1) {
                (&DAT_006adb2b)[s.local_8 + (s.local_10 + 0x30) * 0xae] = (char)((rand() << 2) / 0x7fff);
            }
            (&DAT_006adb34)[(s.local_10 + 0x30) * 0xae] = s.uVar1;
        }
    }
}
