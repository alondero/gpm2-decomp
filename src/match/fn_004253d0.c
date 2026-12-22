// MATCH: exact
// Oracle function at virtual address 0x004253d0.

extern int DAT_006b7430;
extern int DAT_006b7434;
extern char DAT_006b7438;
int FUN_00407da0(unsigned int param_1, int param_2, unsigned int param_3, int param_4, unsigned int param_5);
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_004253d0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6,
    int param_7)
{
    struct {
        int iVar2;
        int local_c;
        int iVar1;
    } s;

    s.iVar1 = param_3 + param_1 - 2;
    s.iVar2 = param_3 - 5;
    if (*(int *)(&DAT_006b7438 + param_6 * 4) != 0) {
        s.local_c = ((param_5 - (&DAT_006b7430)[param_6]) * s.iVar2) / *(int *)(&DAT_006b7438 + param_6 * 4)
            ;
        s.local_c = (s.local_c < s.iVar2 ? s.local_c : s.iVar2) > 0 ? (s.local_c < s.iVar2 ? s.local_c : s.iVar2) : 0;
    }
    else {
        if (param_5 >= (int)(&DAT_006b7434)[param_6]) {
            s.local_c = s.iVar2;
        }
        else {
            s.local_c = 0;
        }
    }
    FUN_0049d850(param_1, param_2, param_3, param_4);
    if (param_7 != 0) {
        FUN_00407da0(s.iVar1 - s.local_c, param_2 + 2, s.iVar1 + 1, param_4 + param_2 - 2, 0xe0);
        FUN_00407de0(s.iVar1 - s.local_c, param_2 + 1, s.iVar1 + 1, param_4 + param_2 - 1, 10, 10, 0);
    }
}
