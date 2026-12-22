// MATCH: exact
// Oracle function at virtual address 0x004f8f10.

extern unsigned char DAT_0058aa28;
extern unsigned char DAT_0058aa2c;
extern unsigned int _DAT_0058aa4c;
extern unsigned int _DAT_0058aa50;

void FUN_004f8f10(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 1; local_8 = local_8 + 1) {
        *(unsigned int *)(&DAT_0058aa2c + local_8 * 4) = 0;
        *(unsigned int *)(&DAT_0058aa28 + local_8 * 4) = *(unsigned int *)(&DAT_0058aa2c + local_8 * 4);
    }
    _DAT_0058aa4c = 0;
    _DAT_0058aa50 = 0;
}
