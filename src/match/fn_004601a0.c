// MATCH: exact
// Oracle function at virtual address 0x004601a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069eb5a;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_006f7344;
extern int DAT_0071760c;
extern char DAT_00717a30;
extern char DAT_00717a34;
extern char DAT_00717a38;
extern char DAT_00717a3c;
extern char s_beingblt_edy_00717a20[];
extern char s_facility_edy_00717a00[];
extern char s_siteover_edy_00717a10[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_00460350(void);
int FUN_00460720(void);
int FUN_004e06a0(int param_1);

void FUN_004601a0(void)
{
    int cVar1;
    int local_c;

    local_c = 0;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_facility_edy_00717a00, DAT_006dc704, 0x5280);
    FUN_00403340(s_siteover_edy_00717a10, DAT_006f7344, 0xc60c);
    FUN_00403340(s_beingblt_edy_00717a20, DAT_006f7344 + 0xc60c, 400);
    FUN_0044e0e0(FUN_00460350, FUN_00460720, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00717a30, 0x23a, 0x199, 5, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_00717a34, 0x168, 0x199, 5, 99, 0, 5, 0);
    FUN_0044e240(0, &DAT_00717a38, 0x122, 0x199, 5, 0x73, 0, 7, 0);
    for (local_c = 0; local_c < 6; local_c = local_c + 1) {
        cVar1 = (&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + local_c];
        FUN_0044e240(local_c, &DAT_00717a3c, 0xd2, local_c * 0x14 + 0x5c, 1, 0, 0,
            (cVar1 == 2 ? 2 : 0) + 0x59, 0x8000);
        if (cVar1 == 1) {
            FUN_00450010(DAT_0071760c - 1);
        }
    }
    FUN_004508b0();
    FUN_0044ead0(0);
    FUN_004e06a0(0x1d);
}
