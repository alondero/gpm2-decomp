// MATCH: exact
// Oracle function at virtual address 0x005131c0. Workflow: docs/MATCHING.md

extern int DAT_0054e12c;
extern unsigned char DAT_006515d4[];
extern short DAT_0066d40a;
extern int DAT_0067d828;
extern short DAT_0067d9d6;
extern unsigned char DAT_0067db2a;
int FUN_004112e0();
void FUN_004a20c0(void (*param_1)(), int param_2);
void FUN_00513600(int param_1,int param_2,int param_3);
void FUN_00513690();
void FUN_00516460();

void FUN_005131c0(int player,int a,int b)
{
    if (DAT_0066d40a == 0 && DAT_0067d9d6 == 0) {
        return;
    }
    DAT_0067d828 = 0;
    DAT_0054e12c = 0;
    DAT_0067db2a = 0;
    if (*(short *)(DAT_006515d4 + player * 0x62) & 1) {
        FUN_00516460();
    } else {
        FUN_00513600(player,a,b);
        if (FUN_004112e0() != 0) {
            FUN_004a20c0(FUN_00513690,0);
        } else {
            FUN_00513690();
        }
    }
}
