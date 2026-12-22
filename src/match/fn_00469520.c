// MATCH: exact
// Oracle function at virtual address 0x00469520.

extern unsigned char DAT_006adb34;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

unsigned int FUN_00469520(unsigned int param_1, int param_2)
{
    int index;

    if (param_2 == 2) {
        return 1;
    }
    index = FUN_004417d0(param_1, param_2);
    if (index-- != 0 && (char)(&DAT_006adb34)[index * 0xae] >= 3) {
        return 1;
    }
    return 0;
}
