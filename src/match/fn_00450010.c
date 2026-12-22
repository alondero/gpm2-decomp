// MATCH: exact
// Oracle function at virtual address 0x00450010.

extern char ui_mode;
extern char DAT_00692fac[];
extern char DAT_006e575c[];

void disable_control(int param_1)
{
    if (param_1 != -1) {
        if (ui_mode == 0xb) {
            *(int *)&DAT_00692fac[param_1 * 64] |= 1;
        } else {
            *(int *)&DAT_006e575c[param_1 * 64] |= 1;
        }
    }
}
