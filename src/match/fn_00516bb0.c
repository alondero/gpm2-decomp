// MATCH: exact
// Oracle function at virtual address 0x00516bb0.

extern int DAT_0054e138;
extern unsigned char *DAT_00638ba8;
extern int page_choice_3;
void FUN_005146b0();
void FUN_00514b30();
void FUN_00516ca0();

void FUN_00516bb0(char command)
{
    if (command != -1) {
        DAT_00638ba8[DAT_0054e138 * 3 + page_choice_3 * 0x606 + 0x519] = 0x64;
        DAT_00638ba8[DAT_0054e138 * 3 + page_choice_3 * 0x606 + 0x518] = 0;
        DAT_00638ba8[DAT_0054e138 * 3 + page_choice_3 * 0x606 + 0x517] = command + 7;
        DAT_00638ba8[page_choice_3 * 0x606 + 0x511] = *(unsigned char *)&DAT_0054e138;
        FUN_00516ca0(page_choice_3);
    }
    FUN_00514b30(1);
    FUN_005146b0(1);
}
