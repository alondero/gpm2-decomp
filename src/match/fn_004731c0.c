// MATCH: exact
// Oracle function at virtual address 0x004731c0.

extern char DAT_00692f94;
extern char DAT_006e5744;
extern char DAT_006e8ef0;

unsigned int FUN_004731c0(int param_1, int param_2)
{
    int local_8;

    switch (param_2) {
    case 0:
        local_8 = 0x5b;
        break;
    case 1:
        local_8 = 0xd;
        break;
    case 2:
        local_8 = 3;
        break;
    }
    if (DAT_006e8ef0 == '\n') {
        if (*(int *)(&DAT_006e5744 + param_1 * 0x40) == local_8) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else if (*(int *)(&DAT_00692f94 + param_1 * 0x40) == local_8) {
        return 1;
    }
    else {
        return 0;
    }
}
