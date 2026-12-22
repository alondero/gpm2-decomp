// MATCH: exact
// Oracle function at virtual address 0x00484d80.

extern int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00589fa4;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066d3b2;
extern unsigned char DAT_0067db2a;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_0071760c;
int FUN_00407550(void);
int FUN_004126e0(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044e9c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_00484ef0(void);
int FUN_00485330(void);
int FUN_00487760(void);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004f7d80(int param_1, unsigned int param_2);
int FUN_0050ac70(void);
unsigned int FUN_0051ef20(int param_1);

void FUN_00484d80(void)
{
    int local_c;
    int local_8;

    DAT_0067db2a = 0;
    DAT_0066d3b2 = 1;
    FUN_00482840(0x40, 0);
    FUN_00487760();
    FUN_0044e0e0(FUN_00484ef0, FUN_00485330, FUN_00407550);
    FUN_0044e800(0, 0, 0x191, 0x280, 0x1cc);
    if (((DAT_0057b2ee != 0) && (DAT_00589fa4 != 200)) && ((&DAT_0057b2e6)[0] != DAT_00589fa4)) {
        FUN_00450010(DAT_0071760c - 1);
    }
    for (local_c = 0; local_c < 0x27; local_c = local_c + 1) {
        if (FUN_0051ef20(local_c) != 0) {
            local_8 = (int)*(short *)(local_c * 0x606 + DAT_00638ba8);
            if (local_8 + 0x13 >= 0x280) {
                local_8 = 0x26d;
            }
            FUN_0044e9c0(local_c, local_8, (int)*(short *)(local_c * 0x606 - -2 + DAT_00638ba8), 0x12, 0xd);
        }
    }
    FUN_0044ead0(0);
    FUN_004126e0();
    FUN_004f7d80(0, DAT_006e932c);
    FUN_004f5770(FUN_004f58c0(1));
    FUN_0050ac70();
}
