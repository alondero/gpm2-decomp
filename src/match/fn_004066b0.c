// MATCH: exact
// Oracle function at virtual address 0x004066b0.

extern int panel_control_count;
extern char DAT_006e5738[];
void add_panel_hotspot();

void add_panel_hotspot_key(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    add_panel_hotspot(param_1, param_2, param_3, param_4, param_5);
    *(int *)&DAT_006e5738[(panel_control_count - 1) * 64] = param_6;
}
