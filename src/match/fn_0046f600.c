// MATCH: exact
// Oracle function at virtual address 0x0046f600.

extern unsigned int DAT_0068039c;
extern unsigned char DAT_00690a10;
extern unsigned char DAT_00692f70;
extern unsigned char DAT_00692f8c;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f94;
extern unsigned char DAT_00692fa8;
extern unsigned int DAT_0071760c;
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0046f3a0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6,
    char *param_7, unsigned int param_8)
{
    FUN_0044e800(0, param_1, param_2, param_3 - param_1, param_4 - param_2);
    strcpy(&DAT_00690a10 + (DAT_0071760c - 1) * 50, param_7);
    *(unsigned int *)(&DAT_00692f70 + (DAT_0071760c - 1) * 0x40) = 3;
    *(unsigned int *)(&DAT_00692f8c + (DAT_0071760c - 1) * 0x40) = param_6;
    *(unsigned int *)(&DAT_00692f90 + (DAT_0071760c - 1) * 0x40) = param_8;
    *(int *)(&DAT_00692fa8 + (DAT_0071760c - 1) * 0x40) = param_3;
    if (param_5 == 0) {
        *(int *)(&DAT_00692f94 + (DAT_0071760c - 1) * 0x40) = param_2 + 2;
    }
    else {
        *(int *)(&DAT_00692f94 + (DAT_0071760c - 1) * 0x40) = param_5;
    }
    FUN_0046f3a0(DAT_0071760c - 1, param_6, param_7, param_8);
    DAT_0068039c = 0;
}
