// MATCH: exact
// Oracle function at virtual address 0x0042b430.

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_0042b430(void)
{
    struct {
        unsigned char *cursor;
        int index;
        unsigned char type;
        unsigned char six;
        unsigned char zero;
        unsigned char payload [81];
    } s;

    if (DAT_0057b2ee != 0) {
        s.cursor = s.payload;
        s.type = 0;
        s.six = 6;
        s.zero = 0;
        for (s.index = 0; s.index < 0x4e; s.index = s.index + 1) {
            *s.cursor = (&DAT_006adb21)[s.index * 0xae] << 2 | (&DAT_006adb22)[s.index * 0xae];
            s.cursor = s.cursor + 1;
        }
        FUN_00506c40(0x50, 0, 0xfe, 0, &s.type, 0x53);
    }
}
