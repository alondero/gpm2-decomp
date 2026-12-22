// MATCH: exact
// Oracle function at virtual address 0x00450060.

extern char DAT_00692fac;
extern char DAT_006e575c;
extern char ui_mode;

unsigned int control_is_disabled(int control)
{
    if (control == -1) {
        return 1;
    }
    if (ui_mode == 11) {
        if (((&DAT_00692fac)[control * 0x40] & 1) == 1) {
            return 1;
        }
    }
    else if (((&DAT_006e575c)[control * 0x40] & 1) == 1) {
        return 1;
    }
    return 0;
}
