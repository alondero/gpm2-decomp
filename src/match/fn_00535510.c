// MATCH: exact
// Oracle function at virtual address 0x00535510.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef void *HDDEDATA;

extern int DAT_00548900[];
extern int DAT_005498f0[];
extern int DAT_0054a8a0[];
extern int DAT_0054bb60[];
extern int DAT_0054cf90[];
extern unsigned char DAT_00661100;
extern unsigned char session_type;
extern int DAT_0054cb58;
int update_race_panel(unsigned int param_1, unsigned int param_2);
int FUN_00535760(int param_1, int param_2, int param_3, int param_4);
void FUN_00535a00(void);
int FUN_00535b30(int param_1);

void FUN_00535510(int param_1, char *param_2, int param_3)
{
    char *local_4;

    local_4 = param_2 + 1;
    switch(*(int *)(local_4 + 2)) {
    case 0x3b:
    case 0x43:
    case 0x4c:
    case 0x52:
    case 0x8a:
    case 0xfe:
        if (FUN_00535760(param_1, *(int *)(local_4 + 2), (int)param_2, param_3) != 0) {
            return;
        }
        break;
    }
LAB_00535666:
    DAT_0054cf90[DAT_0054cb58] = param_3;
    DAT_0054bb60[DAT_0054cb58] = (int)param_2;
    DAT_0054a8a0[DAT_0054cb58] = param_1;
    DAT_005498f0[DAT_0054cb58] = *(int *)(local_4 + 2);
    DAT_00548900[DAT_0054cb58] = FUN_00535b30(DAT_0054cb58);
    if (DAT_00548900[DAT_0054cb58] != 0) {
        DAT_0054cb58 = DAT_0054cb58 + 1;
        if (DAT_0054cb58 >= 1000) {
            DAT_0054cb58 = DAT_0054cb58 - 1;
        }
        if (0x19 < DAT_0054cb58) {
            FUN_00535a00();
            if (session_type != 0) {
                DAT_00661100 = 8;
                update_race_panel(0x20, 1);
            }
        }
    }
    else {
        FUN_00535a00();
        if (session_type != 0) {
            DAT_00661100 = 8;
            update_race_panel(0x20, 1);
        }
    }
}
