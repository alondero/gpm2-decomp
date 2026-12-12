// MATCH: exact
// Oracle function at virtual address 0x0052a830. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;

int FUN_0052a830(int slot)
{
    int pp;
    int mm;

    pp = -1;
    mm = 0;
    for (; mm < 4; mm++) {
        if (DAT_00638ba8[(&mm)[0] + slot * 0x606 + 0x5e] != 0xff &&
            DAT_00638ba8[(&mm)[0] + slot * 0x606 + 0x5e] >= DAT_00638ba8[slot * 0x606 + 0x21]) {
            pp = DAT_00638ba8[(&mm)[0] + slot * 0x606 + 0x5e];
            break;
        }
    }
    return pp;
}
