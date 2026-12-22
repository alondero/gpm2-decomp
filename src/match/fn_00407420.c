// MATCH: exact
// Oracle function at virtual address 0x00407420.

extern int panel_control_count;
extern int panel_flags;
extern char DAT_006e5720[];
void add_panel_hotspot();

void FUN_00407420(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    add_panel_hotspot(param_1, param_2, param_3, param_4, param_5);
    *(int *)&DAT_006e5720[(panel_control_count - 1) * 64] = 0xa;
    panel_flags |= 0x10;
}
