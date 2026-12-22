// MATCH: exact
// Oracle function at virtual address 0x004a1880.

extern unsigned char DAT_00651110;
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);

void FUN_004a1880(void)
{
    struct {
        int index;
        int y;
        int x;
    } f;

    f.index = 0;
    f.x = 0x17;
    f.y = 0xac;
    for (; f.index < 0x10e; f.index = f.index + 1) {
        FUN_00405530(f.x, f.y, f.x, 0xb6, (unsigned int)(unsigned char)(&DAT_00651110)[f.index]);
        f.x = f.x + 1;
    }
}
