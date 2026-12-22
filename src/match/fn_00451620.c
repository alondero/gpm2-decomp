// MATCH: exact
// Oracle function at virtual address 0x00451620.

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f80;
extern char DAT_00692fa8;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern char DAT_006e5730;
extern char DAT_006e5758;
extern char DAT_006e8ef0;
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00451620(int param_1, int param_2)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
    } s;

    if (DAT_006e8ef0 == '\n') {
        s.local_10 = (&DAT_006e5724)[param_1 * 0x10];
        s.local_14 = (&DAT_006e5728)[param_1 * 0x10];
        s.local_8 = *(int *)(&DAT_006e5758 + param_1 * 0x40) - s.local_10;
        s.local_c = *(int *)(&DAT_006e5730 + param_1 * 0x40) - s.local_14;
    }
    else {
        s.local_10 = *(int *)(&DAT_00692f74 + param_1 * 0x40);
        s.local_14 = *(int *)(&DAT_00692f78 + param_1 * 0x40);
        s.local_8 = *(int *)(&DAT_00692fa8 + param_1 * 0x40) - s.local_10;
        s.local_c = *(int *)(&DAT_00692f80 + param_1 * 0x40) - s.local_14;
    }
    FUN_0049d850(s.local_10, s.local_14, s.local_8, s.local_c);
    if (param_2 != 0) {
        FUN_0044d6a0(s.local_10, s.local_14, s.local_8, s.local_c);
    }
}
