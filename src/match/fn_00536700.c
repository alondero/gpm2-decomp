// MATCH: exact
// Oracle function at virtual address 0x00536700. Workflow: docs/MATCHING.md

extern int DAT_0054cb90;
extern unsigned char DAT_0054ccb0[];
extern unsigned char DAT_0071c810[];
int FUN_00535f40();
int strcmp();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int dialog,int item,int message,int wparam,int lparam);

void FUN_00536700(int param_1)
{
    int pp;
    int mm;
    int jj;
    int ww;

    pp = 0;
    SendDlgItemMessageA(param_1,0x3f5,0x14b,0,0);
    mm = FUN_00535f40((int)&DAT_0054cb90);
    for (ww = 0; ww < 0xd; ww++) {
        for (jj = 0; jj < 4; jj++) {
            if (strcmp((char *)(DAT_0071c810 + ww * 10),(char *)(DAT_0054ccb0 + jj * 70 + 0x18)) == 0) {
                break;
            }
        }
        if (jj < 4 && jj != (mm + 0)) {
            continue;
        }
        {
            SendDlgItemMessageA(param_1,0x3f5,0x143,0,(int)(DAT_0071c810 + ww * 10));
            SendDlgItemMessageA(param_1,0x3f5,0x151,pp,ww);
            pp++;
        }
    }
    SendDlgItemMessageA(param_1,0x3f5,0x14d,-1,(int)(DAT_0054ccb0 + mm * 70 + 0x18));
}
