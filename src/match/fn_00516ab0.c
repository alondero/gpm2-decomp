// MATCH: exact
// Oracle function at virtual address 0x00516ab0.

extern int panel_control;
extern int DAT_0054e138;
extern int DAT_0069c99c;
extern unsigned char *DAT_00638ba8;
void FUN_00406e20();
void FUN_00514b30();

void FUN_00516ab0(void)
{
    int mode;

    mode = panel_control;
    goto condition;
body:
    DAT_00638ba8[DAT_0054e138 * 3 + DAT_0069c99c * 0x606 + 0x519] = 100;
    DAT_00638ba8[DAT_0054e138 * 3 + DAT_0069c99c * 0x606 + 0x518] = 0;
    DAT_00638ba8[DAT_0054e138 * 3 + DAT_0069c99c * 0x606 + 0x517] = panel_control + 6;
    DAT_00638ba8[DAT_0069c99c * 0x606 + 0x511] = DAT_0054e138;
tail:
    do {
        FUN_00406e20(0);
        if (panel_control != 0) {
            FUN_00514b30(1);
        }
        goto end;
    dead_end_jump: goto end;
    condition: ;
    } while (mode == 0);
    goto body;
end:
    ;
}
