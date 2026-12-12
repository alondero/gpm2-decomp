// MATCH: exact
// Oracle function at virtual address 0x00504ca0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern int DAT_006dc700[];
extern int DAT_0071b944;
int FUN_005066c0();
int FUN_00506c40();

int FUN_00504ca0()
{
    FUN_005066c0();
    if (DAT_0057b2ee != 0) {
        FUN_00506c40(0x12, 0, 0xfe, 0, DAT_006dc700, 1);
    }
    DAT_0071b944 = 0;
    return 1;
}
