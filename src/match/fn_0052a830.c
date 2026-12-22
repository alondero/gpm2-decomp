// MATCH: exact
// Oracle function at virtual address 0x0052a830.

extern unsigned char *DAT_00638ba8;

int next_pit_lap(int slot)
{
    int result;
    int i;

    result = -1;
    i = 0;
    for (; i < 4; i++) {
        if (DAT_00638ba8[(&i)[0] + slot * 0x606 + 0x5e] != 0xff &&
            DAT_00638ba8[(&i)[0] + slot * 0x606 + 0x5e] >= DAT_00638ba8[slot * 0x606 + 0x21]) {
            result = DAT_00638ba8[(&i)[0] + slot * 0x606 + 0x5e];
            break;
        }
    }
    return result;
}
