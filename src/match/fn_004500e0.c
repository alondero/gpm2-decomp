// MATCH: exact
// Oracle function at virtual address 0x004500e0.

extern char DAT_00692fac;
extern char DAT_006e575c;
extern char DAT_006e8ef0;

unsigned int FUN_004500e0(int param_1)
{
    if (param_1 == -1) {
        return 1;
    }
    if (DAT_006e8ef0 == 11) {
        if (((&DAT_00692fac)[param_1 * 0x40] & 2) == 2) {
            return 1;
        }
    }
    else if (((&DAT_006e575c)[param_1 * 0x40] & 2) == 2) {
        return 1;
    }
    return 0;
}
