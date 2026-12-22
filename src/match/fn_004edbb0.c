// MATCH: exact
// Oracle function at virtual address 0x004edbb0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern unsigned int DAT_005b03e4;
extern unsigned char DAT_00715008;
int FUN_004edd10(int param_1);
unsigned int FUN_004ee790(LPCSTR param_1);
unsigned int FUN_004ee7d0(LPVOID param_1, int param_2);
int strcat();
int strcpy();

int FUN_004edbb0(int param_1, char *param_2)
{
    char local_d0 [200];
    int local_8;

    local_8 = FUN_004ee790(param_2);
    if (local_8 < 0) {
        strcpy(local_d0, &DAT_00715008);
        strcat(local_d0, param_2);
        param_2 = local_d0;
        local_8 = FUN_004ee790(param_2);
    }
    if (local_8 >= 0) {
        local_8 = FUN_004ee7d0(param_1, 0x80);
        if (local_8 >= 0) {
            *(char **)(param_1 + 0x84) = param_2;
            if (*(unsigned short *)(param_1 + 4) == 0xaf12) {
                *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) * 1000) / 0x46;
                _llseek(DAT_005b03e4, *(LONG *)(param_1 + 0x50), 0);
                return 0;
            }
            if (*(unsigned short *)(param_1 + 4) == 0xaf11) {
                *(unsigned int *)(param_1 + 0x50) = 0x80;
                *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) * 1000) / 0x46;
                return 0;
            }
            else {
                local_8 = -2;
            }
        }
        FUN_004edd10(1);
    }
    return local_8;
}
