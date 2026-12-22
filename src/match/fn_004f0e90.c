// MATCH: exact
// Oracle function at virtual address 0x004f0e90.

extern unsigned char DAT_006bec2e;
int rand();

void FUN_004f0e90(void)
{
    char roll;
    int i;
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
    for (i = 0; i < 4; i = i + 1) {
    choose_unique:
        roll = (char)((rand() * 10) / 0x7fff);
        if (pp[roll] == -1) goto choose_unique;
        *(short *)(&DAT_006bec2e + i * 0x24) = (short)roll;
        pp[roll] = -1;
    }
}
