// MATCH: exact
// Oracle function at virtual address 0x00516bb0. Workflow: docs/MATCHING.md

extern int DAT_0054e138;
extern unsigned char *DAT_00638ba8;
extern int DAT_0069c99c;
void FUN_005146b0();
void FUN_00514b30();
void FUN_00516ca0();

void FUN_00516bb0(char command)
{
    if (command != -1) {
        DAT_00638ba8[DAT_0054e138 * 3 + DAT_0069c99c * 0x606 + 0x519] = 0x64;
        DAT_00638ba8[DAT_0054e138 * 3 + DAT_0069c99c * 0x606 + 0x518] = 0;
        DAT_00638ba8[DAT_0054e138 * 3 + DAT_0069c99c * 0x606 + 0x517] = command + 7;
        DAT_00638ba8[DAT_0069c99c * 0x606 + 0x511] = *(unsigned char *)&DAT_0054e138;
        FUN_00516ca0(DAT_0069c99c);
    }
    FUN_00514b30(1);
    FUN_005146b0(1);
}
