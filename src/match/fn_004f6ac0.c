// MATCH: exact
// Oracle function at virtual address 0x004f6ac0.

extern char DAT_0058abc8;
extern char DAT_0058abcc;
extern int DAT_005b01f8;
extern short DAT_00645d00;
extern int DAT_0071b33c;
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004a1450(void);
int FUN_004f58c0(int param_1);
int FUN_004f6ce0(void);
int FUN_004f7070(int param_1, int param_2);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);

void FUN_004f6ac0(void)
{
    int pp;
    int mm;

    pp = FUN_004f58c0(7);
    mm = 1;
    if (pp != -1) {
        if (FUN_004f86d0(pp) == -1) {
            mm = 0;
        }
        if ((*(int *)(&DAT_0058abc8 + DAT_0071b33c * 0x555a) != 0) &&
            (*(int *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a) != 0)) {
            FUN_004a1450();
            FUN_00427b70(0x1a, 0x22, 0x108, 0x8a, 10);
            DAT_005b01f8 = 0;
            FUN_004f6ce0();
            FUN_004f7070((int)DAT_00645d00, 0xe0, 0);
        }
        if (mm != 0) {
            FUN_004f8830();
        }
    }
}
