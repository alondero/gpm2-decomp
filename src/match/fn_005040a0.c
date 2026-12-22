// MATCH: exact
// Oracle function at virtual address 0x005040a0.

extern int DAT_00589fd0;
extern int DAT_00589fc0;
void FUN_00506b60();

void FUN_005040a0(int mode)
{
    int header[6];

    DAT_00589fd0 = 1;
    DAT_00589fc0 = mode;
    header[4] = 0x19;
    FUN_00506b60(0xfe, 0, header);
}
