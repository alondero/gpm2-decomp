// MATCH: exact
// Oracle function at virtual address 0x004279b0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb5a;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

int FUN_004279b0(void)
{
    struct {
        int index;
        int best_index;
        int result;
        int best_value;
    } f;

    f.best_value = 0x7fff;
    for (f.index = 0; f.index < 0xd; f.index = f.index + 1) {
        if ((&DAT_0069eb3b)[f.index * 0xe78] == 0) {
            if ((int)(unsigned int)*(unsigned short *)(&DAT_006adb5a + (FUN_004417d0(f.index, 0) - 1) * 0xae) <
                (int)(unsigned int)(unsigned short)f.best_value) {
                if (FUN_004417d0(f.index, 2) != 0) {
                    f.best_value = (unsigned int)*(unsigned short *)(&DAT_006adb5a +
                        (FUN_004417d0(f.index, 0) - 1) * 0xae);
                    f.best_index = f.index;
                }
            }
        }
    }
    f.result = FUN_004417d0(f.best_index, 2) - 1;
    return f.result;
}
