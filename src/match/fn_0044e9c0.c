// MATCH: exact
// Oracle function at virtual address 0x0044e9c0.

extern int control_count;
extern int page_flags;
extern char DAT_00692f70[];
void add_hotspot();

void FUN_0044e9c0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    add_hotspot(param_1, param_2, param_3, param_4, param_5);
    *(int *)&DAT_00692f70[(control_count - 1) * 64] = 0xa;
    page_flags |= 0x10;
}
