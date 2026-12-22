// MATCH: exact
// Oracle function at virtual address 0x00481710.

extern unsigned char DAT_006510e0;
extern unsigned char DAT_0067dbcc;

void FUN_00481710(unsigned int param_1)
{
    int i;
    int count;

    count = 0;
    if (DAT_0067dbcc == 0) {
    }
    else {
        for (i = 0; i < (int)(unsigned int)DAT_0067dbcc; i = i + 1) {
            if (i != param_1) {
                (&DAT_006510e0)[count] = (&DAT_006510e0)[i];
                count = count + 1;
            }
        }
        --DAT_0067dbcc;
    }
}
