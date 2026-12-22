// MATCH: exact
// Oracle function at virtual address 0x004b3690.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
typedef DWORD MCIERROR;
#undef strcat
#undef strcpy

extern unsigned short DAT_006b4754;
extern unsigned int DAT_006e932c;
extern unsigned char DAT_00715008;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern char s_gpm2_wal__0071946c[];
extern char s_gpm2_wav__00719460[];
MCIERROR FUN_004b3770(unsigned char param_1, unsigned int param_2, unsigned int param_3);
int strcat();
int strcpy();

void FUN_004b3690(unsigned int param_1, LPCSTR param_2)
{
    char local_6c [100];
    HFILE local_8;

    local_8 = _lopen(param_2, 0);
    if (local_8 == -1) {
        strcpy(local_6c, &DAT_00715008);
        local_6c[3] = 0;
        if ((DAT_006b4754 & 2) != 0) {
            strcat(local_6c, s_gpm2_wav__00719460);
        }
        else {
            strcat(local_6c, s_gpm2_wal__0071946c);
        }
    }
    else {
        local_6c[0] = 0;
    }
    _lclose(local_8);
    strcat(local_6c, param_2);
    strcpy(&DAT_007192c0, local_6c);
    strcpy(&DAT_007191f8, local_6c);
    FUN_004b3770(0, DAT_006e932c, local_6c);
    return;
}
