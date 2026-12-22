// MATCH: exact
// Oracle function at virtual address 0x00503d30.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#define strncpy strncpy_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef strcat
#undef strcpy
#undef strlen
#undef strncpy

extern unsigned char DAT_0071b830;
extern unsigned char DAT_0071b84c;
extern unsigned char DAT_0071b85c;
extern unsigned char DAT_0071b860;
extern unsigned char DAT_0071b86c;
extern unsigned char DAT_0071b870;
extern unsigned char DAT_0071b880;
extern unsigned char DAT_0071b884;
extern unsigned char DAT_0071b894;
extern unsigned char DAT_0071b898;
extern char s_19200_0071b844[];
extern char s_GPM2MICP_INI_0071b638[];
extern char s_MASTER_0071b89c[];
extern char s_NETWORK_0071b83c[];
extern char s_NETWORK_0071b854[];
extern char s_NETWORK_0071b864[];
extern char s_NETWORK_0071b878[];
extern char s_NETWORK_0071b88c[];
extern char s_NETWORK_0071b8a4[];
extern char s_PHONE_0071b834[];
int atoi();
int atol();
int strcat();
int strcpy();
int strlen();
int strncpy();

void FUN_00503d30(int *param_1)
{
    char acStack_c8[200];

    GetPrivateProfileStringA
        (s_NETWORK_0071b83c, s_PHONE_0071b834, &DAT_0071b830, (LPSTR)acStack_c8, 200,
        s_GPM2MICP_INI_0071b638);
    strncpy((char *)(param_1 + 8), acStack_c8, 0x14);
    GetPrivateProfileStringA
        (s_NETWORK_0071b854, &DAT_0071b84c, s_19200_0071b844, (LPSTR)acStack_c8, 200,
        s_GPM2MICP_INI_0071b638);
    param_1[2] = atol(acStack_c8);
    GetPrivateProfileStringA
        (s_NETWORK_0071b864, &DAT_0071b860, &DAT_0071b85c, (LPSTR)acStack_c8, 200,
        s_GPM2MICP_INI_0071b638);
    param_1[1] = atoi(acStack_c8);
    if ((param_1[1] < 0) || (3 < param_1[1])) {
        param_1[1] = 1;
    }
    GetPrivateProfileStringA
        (s_NETWORK_0071b878, &DAT_0071b870, &DAT_0071b86c, (LPSTR)acStack_c8, 200,
        s_GPM2MICP_INI_0071b638);
    *param_1 = atoi(acStack_c8);
    if (*param_1 < 0) {
        *param_1 = 0;
    }
    GetPrivateProfileStringA
        (s_NETWORK_0071b88c, &DAT_0071b884, &DAT_0071b880, (LPSTR)acStack_c8, 200,
        s_GPM2MICP_INI_0071b638);
    if (acStack_c8[strlen(acStack_c8) - 1] != '\\') {
        strcat(acStack_c8, &DAT_0071b894);
    }
    strcpy((char *)(param_1 + 0xd), acStack_c8);
    *(unsigned char *)(param_1 + 0xd) = 0;
    GetPrivateProfileStringA
        (s_NETWORK_0071b8a4, s_MASTER_0071b89c, &DAT_0071b898, (LPSTR)(param_1 + 0x3f), 0x32,
        s_GPM2MICP_INI_0071b638);
    switch (param_1[2]) {
    default:
        param_1[3] = 0;
        break;
    case 0x3840:
        param_1[3] = 1;
        break;
    case 0x4b00:
        param_1[3] = 2;
        break;
    case 0x7080:
        param_1[3] = 3;
        break;
    }
}
