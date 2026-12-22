// MATCH: exact
// Oracle function at virtual address 0x004f1b20.

extern unsigned char DAT_006e8b30;
unsigned int FUN_004f1d60(unsigned int param_1, int param_2, unsigned int param_3);

unsigned int FUN_004f1b20(int param_1, int param_2)
{
    struct {
        int scaled;
        int value;
    } f;

    f.scaled = (param_2 - 8) / 8 * 5;
    f.value = *(int *)(&DAT_006e8b30 + param_1 * 0x24);
    f.value = FUN_004f1d60(f.value, f.scaled, 0xfa);
    return f.value;
}
