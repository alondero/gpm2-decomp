// MATCH: exact
// Oracle function at virtual address 0x00450270.

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern char DAT_00692fac;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern int DAT_006e572c;
extern char DAT_006e5730;
extern char DAT_006e575c;
extern char DAT_006e8ef0;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);

void FUN_00450270(int param_1, int param_2)
{
    int local_14;
    int local_10;
    int local_c;
    int local_8;

    local_c = *(int *)(&DAT_00692f74 + param_1 * 0x40);
    local_10 = *(int *)(&DAT_00692f78 + param_1 * 0x40);
    local_8 = *(int *)(&DAT_00692f7c + param_1 * 0x40) - local_c;
    local_14 = *(int *)(&DAT_00692f80 + param_1 * 0x40) - local_10;
    if (DAT_006e8ef0 == '\n') {
        local_c = (&DAT_006e5724)[param_1 * 0x10];
        local_10 = (&DAT_006e5728)[param_1 * 0x10];
        local_8 = (&DAT_006e572c)[param_1 * 0x10] - local_c;
        local_14 = *(int *)(&DAT_006e5730 + param_1 * 0x40) - local_10;
        *(unsigned int *)(&DAT_006e575c + param_1 * 0x40) =
            *(unsigned int *)(&DAT_006e575c + param_1 * 0x40) & 0xfffffffe;
        FUN_00406830(param_1, 4);
    }
    else {
        *(unsigned int *)(&DAT_00692fac + param_1 * 0x40) =
            *(unsigned int *)(&DAT_00692fac + param_1 * 0x40) & 0xfffffffe;
        FUN_0044eb90(param_1, 4);
    }
    if (param_2 != 0) {
        FUN_0044d6a0(local_c, local_10, local_8, local_14 + 2);
    }
}
