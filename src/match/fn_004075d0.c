// MATCH: exact
// Oracle function at virtual address 0x004075d0. Workflow: docs/MATCHING.md

extern short DAT_006adb1c;

int FUN_004075d0()
{
    DAT_006adb1c++;
    if (DAT_006adb1c == 0x32) {
        DAT_006adb1c = 0;
    }
    return DAT_006adb1c;
}
