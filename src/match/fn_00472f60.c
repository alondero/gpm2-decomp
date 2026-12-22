// MATCH: exact
// Oracle function at virtual address 0x00472f60.

extern char DAT_00692f90;
extern char DAT_00692f94;
extern char DAT_006e5740;
extern char DAT_006e5744;
extern char DAT_006e8ef0;

void FUN_00472f60(int param_1, int param_2)
{
    int local_8;
    local_8 = 0xb4;
    switch (param_2) {
    case 0:
        local_8 = 0xb4;
        break;
    case 1:
        local_8 = 0x18;
        break;
    case 2:
        local_8 = 4;
        break;
    }
    if (DAT_006e8ef0 == '\n') {
        *(int *)(&DAT_006e5744 + param_1 * 0x40) = local_8 - *(int *)(&DAT_006e5744 + param_1 * 0x40);
        *(int *)(&DAT_006e5740 + param_1 * 0x40) = *(int *)(&DAT_006e5744 + param_1 * 0x40) - 1;
    }
    else {
        *(int *)(&DAT_00692f94 + param_1 * 0x40) = local_8 - *(int *)(&DAT_00692f94 + param_1 * 0x40);
        *(int *)(&DAT_00692f90 + param_1 * 0x40) = *(int *)(&DAT_00692f94 + param_1 * 0x40) - 1;
    }
}
