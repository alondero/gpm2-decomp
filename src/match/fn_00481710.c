// MATCH: exact
// Oracle function at virtual address 0x00481710.

extern unsigned char DAT_006510e0;
extern unsigned char DAT_0067dbcc;

void FUN_00481710(unsigned int param_1)
{
    int local_c;
    int local_8;

    local_8 = 0;
    if (DAT_0067dbcc == 0) {
    }
    else {
        for (local_c = 0; local_c < (int)(unsigned int)DAT_0067dbcc; local_c = local_c + 1) {
            if (local_c != param_1) {
                (&DAT_006510e0)[local_8] = (&DAT_006510e0)[local_c];
                local_8 = local_8 + 1;
            }
        }
        --DAT_0067dbcc;
    }
}
