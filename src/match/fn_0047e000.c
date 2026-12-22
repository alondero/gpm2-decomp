// MATCH: exact
// Oracle function at virtual address 0x0047e000.

extern unsigned char DAT_0069ed20;

int FUN_0047e000(int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0x1e; local_c++) {
        if ((&DAT_0069ed20)[param_1 * 0xe78 + local_c] != 0xff) {
            local_8 = local_8 + *(int *)(&DAT_0069ed20 + (param_1 * 0x39e + 7) * 4 + 2 + local_c * 4);
        }
    }
    return local_8;
}
