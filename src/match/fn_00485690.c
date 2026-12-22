// MATCH: exact
// Oracle function at virtual address 0x00485690.

extern unsigned int DAT_006be744;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_0071888c;
extern unsigned int _DAT_00645fcc;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066b0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
int FUN_00485790(void);
int FUN_00485b50(void);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004f7d80(int param_1, unsigned int param_2);

void FUN_00485690(unsigned int param_1)
{
    _DAT_00645fcc = param_1;
    FUN_00405b30(&DAT_0071888c, 100, 0x32, 1, FUN_00485790, FUN_00485b50);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006be744 = 0;
    DAT_006e8eec = DAT_006be744;
    FUN_004066b0(0, 0, 0, 0x280, 0x1cc, 0x401b);
    FUN_004066b0(0, 0, 0, 10, 10, 0x4026);
    FUN_004066b0(0, 0, 0, 10, 10, 0x4028);
    FUN_004066b0(0, 0, 0, 10, 10, 0x4027);
    FUN_004066b0(0, 0, 0, 10, 10, 0x4025);
    FUN_00406770(0);
    FUN_004f7d80(0, DAT_006e932c);
    FUN_004f5770(FUN_004f58c0(1));
}
