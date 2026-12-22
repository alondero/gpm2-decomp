// MATCH: exact
// Oracle function at virtual address 0x0044eaf0.

typedef int code();

extern unsigned char DAT_00690a04;
extern int (*DAT_00695f00)();
extern int (*DAT_006b741c)();
extern int DAT_00717608;
extern int control_count;
int FUN_004079d0(unsigned int param_1);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00451140(void);

void FUN_0044eaf0(int param_1)
{
    int local_8;

    local_8 = 0;
    (*DAT_00695f00)();
    if (DAT_00690a04 != 0) {
        FUN_00451140();
    }
    for (; local_8 < control_count; local_8 = local_8 + 1) {
        FUN_0044eb90(local_8, 4);
    }
    FUN_004079d0(4);
    if (DAT_006b741c != (code *)0x0) {
        (*DAT_006b741c)();
    }
    if ((param_1 & 4) == 0) {
        FUN_0044d670(0, 0, 0x280, 0x1cb);
    }
    DAT_00717608 = 0;
}
