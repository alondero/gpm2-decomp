// MATCH: exact
// Oracle function at virtual address 0x004056c0.

#define WIN32_LEAN_AND_MEAN
#define _chdir _chdir_hidden
#define _getdcwd _getdcwd_hidden
#define _getdrive _getdrive_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _chdir
#undef _getdcwd
#undef _getdrive
#undef sprintf
#undef strcat
#undef strcpy

extern unsigned char DAT_006dadf0;
extern unsigned int DAT_006dc714;
extern unsigned char DAT_006dd3f0;
extern unsigned int DAT_006e8ee8;
extern unsigned short DAT_0071525c;
extern unsigned char DAT_00715278;
extern unsigned char DAT_007152b4;
extern char s_GPM2MICP_INI_00715260[];
extern char s_GPM2MICP_INI_0071529c[];
extern char s_GPM_PATHS_00715280[];
extern char s_GPM_PATHS_007152bc[];
extern char s__stunnel1_wtd_0071528c[];
extern char s_c__gpm2_00715270[];
extern char s_c__gpm2_007152ac[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int _chdir();
int _getdcwd();
int _getdrive();
int sprintf();
int strcat();
int strcpy();

void FUN_004056c0(void)
{
    unsigned short local_d0 [2];
    CHAR local_cc [200];

    local_d0[0] = DAT_0071525c;
    if (DAT_006dc714 != 0) {
        GetPrivateProfileStringA
            (s_GPM_PATHS_00715280, &DAT_00715278, s_c__gpm2_00715270, local_cc, 200,
            s_GPM2MICP_INI_00715260);
        _chdir(local_cc);
    }
    DAT_006e8ee8 = _getdrive();
    _getdcwd(DAT_006e8ee8, &DAT_006dd3f0, 0x104);
    strcpy(&DAT_006dadf0, &DAT_006dd3f0);
    strcat(&DAT_006dadf0, (char *)local_d0);
    sprintf(local_cc, s__stunnel1_wtd_0071528c, &DAT_006dadf0);
    if (FUN_00403340(local_cc, local_cc, 0) == 0) {
        GetPrivateProfileStringA
            (s_GPM_PATHS_007152bc, &DAT_007152b4, s_c__gpm2_007152ac, &DAT_006dadf0, 0x104,
            s_GPM2MICP_INI_0071529c);
        strcat(&DAT_006dadf0, (char *)local_d0);
    }
    return;
}
