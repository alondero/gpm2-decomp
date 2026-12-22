// MATCH: exact
// Oracle function at virtual address 0x00417310.

extern unsigned char DAT_0069eb30;

int FUN_00417310(int param_1, int param_2)
{
    unsigned char *entry;

    entry = (unsigned char *)&DAT_0069eb30 + (param_1 * 0xe78 + param_2) + 0x809;
    if (!((int)*entry < 5)) {
        return 0;
    }
    else {
        return 1;
    }
}
