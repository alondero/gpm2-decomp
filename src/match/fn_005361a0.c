// MATCH: exact
// Oracle function at virtual address 0x005361a0.

extern char DAT_00536840[];
extern char DAT_005370e0[];
extern int DAT_005424ec;
extern int DAT_005488f8;
extern int DAT_005498c4;
extern int DAT_005498d4;
extern int DAT_0054b840;
extern char DAT_0054cb90[];
extern char DAT_0054cc30;
extern char DAT_0054ccb0[];
extern int DAT_0054ccc4;
extern int network_player;
extern char DAT_0071c810[];
extern int DAT_0071c8c4;
extern int DAT_0071c8d8;
extern int centre_window();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
extern int strcpy();

int __stdcall FUN_005361a0(int param_1, int param_2, int param_3, int param_4)
{
    switch (param_2) {
    case 0x110:
        DAT_005498c4 = 2;
        centre_window(param_1, DAT_005424ec);
        return 1;
    case 0x111:
        switch ((unsigned int)param_3) {
        case 0x3ee:
            EndDialog(param_1, 0);
            DAT_0071c8c4 = 0;
            network_player = 1;
            DAT_0054b840 = (int)DAT_005370e0;
            DialogBoxParamA(DAT_005488f8, 0x6b, DAT_005424ec, DAT_0054b840, 0);
            return 1;
        case 0x3ef:
            DAT_0071c8d8 = 2;
            strcpy((int)DAT_0054ccb0, (int)DAT_0054cb90);
            DAT_0054ccc4 = 0;
            strcpy((int)(DAT_0054ccb0 + 0x18), (int)DAT_0071c810);
            DAT_0071c8c4 = 1;
            EndDialog(param_1, 0);
            DAT_005498d4 = (int)DAT_00536840;
            DialogBoxParamA(DAT_005488f8, 0x67, DAT_005424ec, DAT_005498d4, 0);
            return 1;
        case 2:
        case 0x3eb:
            EndDialog(param_1, 0);
            DAT_0054cc30 = 0;
            return 1;
        }
        break;
    }
    return 0;
}
