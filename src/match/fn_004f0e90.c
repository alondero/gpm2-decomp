// MATCH: exact
// Oracle function at virtual address 0x004f0e90.

extern unsigned char DAT_006bec2e;
int rand();

void FUN_004f0e90(void)
{
    char jj;
    int mm;
    char pp [12];

    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    pp[4] = 0;
    pp[5] = 0;
    pp[6] = 0;
    pp[7] = 0;
    pp[8] = 0;
    pp[9] = 0;
    for (mm = 0; mm < 4; mm = mm + 1) {
    choose_unique:
        jj = (char)((rand() * 10) / 0x7fff);
        if (pp[jj] == -1) goto choose_unique;
        *(short *)(&DAT_006bec2e + mm * 0x24) = (short)jj;
        pp[jj] = -1;
    }
}
