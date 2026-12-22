// MATCH: exact
// Oracle function at virtual address 0x004433b0.

extern int DAT_006be744;
extern int DAT_006e8eec;
extern char DAT_006e8ef0;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_004433b0(unsigned int param_1, int param_2, int param_3, int param_4, unsigned int param_5)
{
    struct {
        int kk;
        int result;
    } s;

    s.result = FUN_00407d40(param_1, param_5);
    s.kk = 0x10;
    if (DAT_006e8ef0 == '\n') {
        param_2 = param_2 + DAT_006e8eec;
        param_3 = param_3 + DAT_006be744;
        FUN_00427b70(param_2, param_3, param_4, s.kk, 0xe);
    }
    else {
        FUN_0049d850(param_2, param_3, param_4, s.kk);
    }
    param_4 = param_4 < s.result ? s.result : param_4;
    FUN_004039a0(param_1, param_2, param_3, param_5);
    goto end;
end:
    ;
}
