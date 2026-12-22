// MATCH: exact
// Oracle function at virtual address 0x00450060.

extern char DAT_00692fac;
extern char DAT_006e575c;
extern char DAT_006e8ef0;

unsigned int FUN_00450060(int param_1)
{
    if (param_1 == -1) {
        return 1;
    }
    if (DAT_006e8ef0 == 11) {
        if (((&DAT_00692fac)[param_1 * 0x40] & 1) == 1) {
            return 1;
        }
    }
    else if (((&DAT_006e575c)[param_1 * 0x40] & 1) == 1) {
        return 1;
    }
    return 0;
}
