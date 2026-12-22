// MATCH: exact
// Oracle function at virtual address 0x0047bae0.

extern unsigned char DAT_006b2e34;
extern unsigned char DAT_006b2e36;

int FUN_0047bae0(int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0x1a; local_c = local_c + 1) {
        if (*(short *)(&DAT_006b2e34 + local_c * 0x1a) == param_1) {
            local_8 = local_8 + *(int *)(&DAT_006b2e36 + local_c * 0x1a);
        }
    }
    return local_8;
}
