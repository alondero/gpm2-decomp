// MATCH: exact
// Oracle function at virtual address 0x0044fd80.

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern char DAT_00692fac;
extern int DAT_0071760c;
char FUN_00403630(int param_1, int param_2, int param_3, int param_4);

int FUN_0044fd80(int param_1)
{
    int index;

    for (index = param_1; index < DAT_0071760c; index = index + 1) {
        if (((((&DAT_00692fac)[index * 0x40] & 1) == 1) == 0)) {
            if (FUN_00403630(*(int *)(&DAT_00692f74 + index * 0x40),
                *(int *)(&DAT_00692f78 + index * 0x40),
                *(int *)(&DAT_00692f7c + index * 0x40),
                *(int *)(&DAT_00692f80 + index * 0x40)) == 1) {
                return index;
            }
        }
    skip_region_body:
        ;
    }
    return 9999;
}
