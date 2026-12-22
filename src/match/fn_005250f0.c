// MATCH: exact
// Oracle function at virtual address 0x005250f0.

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern char DAT_00638d00;
extern short DAT_006811a0;
extern short DAT_006811a6;
extern char DAT_006811a8;
extern char DAT_006811ac;
extern char DAT_006f7390;
extern char s_L_pos____d_0071c470[];
extern char s_R_pos____d_0071c47c[];
extern char s_Total____d_0071c488[];
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_005250f0(int param_1)
{
    char local_24 [32];

    if (param_1 != 0) {
        FUN_0049d850(0x14, 0x73, 0x6e, 0x46);
    }
    FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfac * 7], 0x14, 0x73, 8, 8, &DAT_00638d00);
    FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfc8 * 7], 0x14, 0x91, 8, 8, &DAT_00638d00);
    FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfac * 7], 0x28, 0x73, 8, 8, &DAT_00638d00);
    FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfc8 * 7], 0x28, 0x91, 8, 8, &DAT_00638d00);
    FUN_004037b0((int)*(short *)(&DAT_006811a8 + DAT_0054dfac * 0xe), 0x3c, 0x73, 0);
    FUN_004037b0((int)*(short *)(&DAT_006811a8 + DAT_0054dfc8 * 0xe), 0x3c, 0x91, 0);
    FUN_004091c0(*(short *)(&DAT_006811ac + DAT_0054dfac * 0xe) != 0, 100, 0x73, 0x14, 0x14, &DAT_006f7390)
        ;
    FUN_004091c0(*(short *)(&DAT_006811ac + DAT_0054dfc8 * 0xe) != 0, 100, 0x91, 0x14, 0x14, &DAT_006f7390)
        ;
    sprintf(local_24, s_L_pos____d_0071c470, DAT_0054dfac);
    FUN_004039a0(local_24, 0x14, 0xa7, 0);
    sprintf(local_24, s_R_pos____d_0071c47c, DAT_0054dfc8);
    FUN_004039a0(local_24, 0x78, 0xa7, 0);
    sprintf(local_24, s_Total____d_0071c488, (int)DAT_006811a0);
    FUN_004039a0(local_24, 0xdc, 0xa7, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x14, 0x73, 200, 100);
    }
}
