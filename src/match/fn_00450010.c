// MATCH: exact
// Oracle function at virtual address 0x00450010.

extern char ui_mode;
extern char DAT_00692fac[];
extern char DAT_006e575c[];

void disable_control(int control)
{
    if (control != -1) {
        if (ui_mode == 0xb) {
            *(int *)&DAT_00692fac[control * 64] |= 1;
        } else {
            *(int *)&DAT_006e575c[control * 64] |= 1;
        }
    }
}
