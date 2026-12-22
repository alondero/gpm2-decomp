// MATCH: exact
// Oracle function at virtual address 0x004e4e90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_005beb80;
extern short DAT_00645d02;
extern int DAT_006dc704;
extern short player_team;
extern int DAT_006e8ed0;
extern char DAT_007153fc;
extern int control_count;
extern char DAT_0071aba8;
extern char DAT_0071abac;
extern char s_cfghots_edy_0071ab9c[];
extern char s_contcanc_edy_0071ab8c[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004b3d40(int param_1);
int FUN_004e4fb0(void);
int FUN_004e5220(void);
int FUN_004e5490(void);

void FUN_004e4e90(void)
{
    if (DAT_00645d02 != 0) {
        DAT_006dc704 = DAT_006e8ed0;
        FUN_004b3d40((int)player_team);
        load_file(s_contcanc_edy_0071ab8c, DAT_006dc704, 0x14a0);
    }
    load_file_block(s_cfghots_edy_0071ab9c, DAT_006dc704 + 0x14a0, 0x14a0, 2);
    FUN_004e5490();
    FUN_0044e0e0((void *)FUN_004e4fb0, (void *)FUN_004e5220, (void *)FUN_00407550);
    FUN_0044e240(0, &DAT_0071aba8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_0071abac, 500, 0x199, 0, 0x401b, 0, 3, 0);
    if (DAT_005beb80 == 0) {
        FUN_00450010(control_count - 1);
    }
    if (DAT_00645d02 == 0) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
    (*(unsigned char *)((char *)&DAT_007153fc + 0)) = 0;
}
