// MATCH: exact
// Oracle function at virtual address 0x0049d1f0.

extern unsigned char DAT_006b4780;

int FUN_0049d1f0(int param_1, int param_2, int param_3)
{
    struct {
        char *row;
        int threshold;
    } f;

    f.row = &DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90;
    f.threshold = (unsigned int)(unsigned char)f.row[2] * 0x19 + 0x294;
    if (*(short *)(f.row + 0x2a) == 6) {
        f.threshold = f.threshold + 10;
    }
    else if (*(short *)(f.row + 0x2a) == 5) {
        f.threshold = f.threshold + 0x14;
    }
    if (f.threshold < param_3) {
        return 0;
        goto function_end;
    }
    return 1;
function_end:
    ;
}
