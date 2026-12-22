// MATCH: exact
// Oracle function at virtual address 0x0044c800.

extern int DAT_006be744;
extern char DAT_006dd4f8;
extern int DAT_006e8eec;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411bf0(unsigned char *param_1);
int strchr();
int strcpy();

int FUN_0044c800(char *param_1)
{
    char *local_70;
    int local_74;
    char local_6c [100];
    int local_8;

    local_8 = (int)DAT_006dd4f8;
    strcpy(local_6c, param_1);
    FUN_00411bf0(local_6c);
    local_70 = strchr(local_6c, 0x3a);
    if (local_70 != (char *)0x0) {
        local_70 = local_70 + 1;
        *local_70 = 0;
        local_70 = local_70 + 1;
    }
    DAT_006dd4f8 = 0xb;
    local_74 = FUN_004039a0(local_6c, DAT_006e8eec + 0xe, DAT_006be744 + 2, 4) + 2;
    if (*local_70 == '~') {
        local_74 = DAT_006e8eec + 0xe;
    }
    if (local_70 != (char *)0x0) {
        local_74 = FUN_004039a0(local_70, local_74, DAT_006be744 + 2, 6);
    }
    DAT_006dd4f8 = (unsigned char)local_8;
    return local_74;
}
