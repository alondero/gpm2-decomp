// MATCH: exact
// Oracle function at virtual address 0x004d20a0.

extern unsigned char DAT_0069eb3b;
int FUN_004d2150(void);

void FUN_004d20a0(void)
{
    int local_24;
    int local_20;
    int local_1c [5];
    int local_8;

    for (local_24 = 0; local_24 < 4; local_24 = local_24 + 1) {
        local_1c[local_24] = 0;
    }
    local_20 = 0;
    for (local_24 = 0; local_24 < 4; local_24 = local_24 + 1) {
        if ((&DAT_0069eb3b)[local_24 * 0xe78] == 5) {
            local_1c[local_20] = local_24;
            local_20 = local_20 + 1;
        }
    }
    local_8 = local_20;
    FUN_004d2150(local_1c);
}
