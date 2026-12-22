// MATCH: exact
// Oracle function at virtual address 0x004e2c10.

extern unsigned char DAT_006ac4d1;
extern int _DAT_00645fca;

unsigned int FUN_004e2c10(void)
{
    int local_8;

    local_8 = DAT_006ac4d1 + 7;
    if (_DAT_00645fca >= 2) {
        local_8 = local_8 + 5;
    }
    if (0x57 < local_8) {
        local_8 = 0x57;
    }
    return local_8;
}
