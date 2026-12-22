// MATCH: exact
// Oracle function at virtual address 0x00451140.

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f9c;
extern int DAT_006f7350;
extern int DAT_0071760c;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);

void FUN_00451140(void)
{
    int local_c;
    int local_8;

    local_8 = 0;
scan:
    local_8 = local_8 + 1;
    if (*(int *)(&DAT_00692f9c + local_8 * 0x40) < 100) goto scan;
    local_c = 0;
    for (; ((local_c < 10 && (local_8 < DAT_0071760c))); local_c = local_c + 1) {
        if (*(int *)(&DAT_00692f9c + local_8 * 0x40) < 100) break;
        FUN_004091c0(*(unsigned int *)(&DAT_00692f90 + local_8 * 0x40),
            *(unsigned int *)(&DAT_00692f74 + local_8 * 0x40),
            *(unsigned int *)(&DAT_00692f78 + local_8 * 0x40), 0x14, 0x14, DAT_006f7350);
        local_8 = local_8 + 1;
    }
}
