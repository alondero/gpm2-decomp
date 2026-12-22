// MATCH: exact
// Oracle function at virtual address 0x00534f80.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_0071ca98;
extern char s_DMLERR_ADVACKTIMEOUT_0071c908[];
extern char s_DMLERR_BUSY_0071c920[];
extern char s_DMLERR_DATAACKTIMEOUT_0071c92c[];
extern char s_DMLERR_DLL_NOT_INITIALIZED_0071c944[];
extern char s_DMLERR_DLL_USAGE_0071c960[];
extern char s_DMLERR_EXECACKTIMEOUT_0071c974[];
extern char s_DMLERR_INVALIDPARAMETER_0071c98c[];
extern char s_DMLERR_LOW_MEMORY_0071c9a4[];
extern char s_DMLERR_MEMORY_ERROR_0071c9b8[];
extern char s_DMLERR_NOTPROCESSED_0071c9cc[];
extern char s_DMLERR_NO_CONV_ESTABLISHED_0071c9e0[];
extern char s_DMLERR_POKEACKTIMEOUT_0071c9fc[];
extern char s_DMLERR_POSTMSG_FAILED_0071ca14[];
extern char s_DMLERR_REENTRANCY_0071ca2c[];
extern char s_DMLERR_SERVER_DIED_0071ca40[];
extern char s_DMLERR_SYS_ERROR_0071ca54[];
extern char s_DMLERR_UNADVACKTIMEOUT_0071ca68[];
extern char s_DMLERR_UNFOUND_QUEUE_ID_0071ca80[];
extern char s_Grand_Prix_Manager_2_00715030[];
int strcpy();

void FUN_00534f80(HWND handle, unsigned int text, int param_3)
{
    char the_text [128];

    if (param_3 == 0) {
    }
    else {
        switch(param_3) {
        case 0x4000:
            strcpy(the_text, s_DMLERR_ADVACKTIMEOUT_0071c908);
            break;
        case 0x4001:
            strcpy(the_text, s_DMLERR_BUSY_0071c920);
            break;
        case 0x4002:
            strcpy(the_text, s_DMLERR_DATAACKTIMEOUT_0071c92c);
            break;
        case 0x4003:
            strcpy(the_text, s_DMLERR_DLL_NOT_INITIALIZED_0071c944);
            break;
        case 0x4004:
            strcpy(the_text, s_DMLERR_DLL_USAGE_0071c960);
            break;
        case 0x4005:
            strcpy(the_text, s_DMLERR_EXECACKTIMEOUT_0071c974);
            break;
        case 0x4006:
            strcpy(the_text, s_DMLERR_INVALIDPARAMETER_0071c98c);
            break;
        case 0x4007:
            strcpy(the_text, s_DMLERR_LOW_MEMORY_0071c9a4);
            break;
        case 0x4008:
            strcpy(the_text, s_DMLERR_MEMORY_ERROR_0071c9b8);
            break;
        case 0x4009:
            strcpy(the_text, s_DMLERR_NOTPROCESSED_0071c9cc);
            break;
        case 0x400a:
            strcpy(the_text, s_DMLERR_NO_CONV_ESTABLISHED_0071c9e0);
            break;
        case 0x400b:
            strcpy(the_text, s_DMLERR_POKEACKTIMEOUT_0071c9fc);
            break;
        case 0x400c:
            strcpy(the_text, s_DMLERR_POSTMSG_FAILED_0071ca14);
            break;
        case 0x400d:
            strcpy(the_text, s_DMLERR_REENTRANCY_0071ca2c);
            break;
        case 0x400e:
            strcpy(the_text, s_DMLERR_SERVER_DIED_0071ca40);
            break;
        case 0x400f:
            strcpy(the_text, s_DMLERR_SYS_ERROR_0071ca54);
            break;
        case 0x4010:
            strcpy(the_text, s_DMLERR_UNADVACKTIMEOUT_0071ca68);
            break;
        case 0x4011:
            strcpy(the_text, s_DMLERR_UNFOUND_QUEUE_ID_0071ca80);
            break;
        default:
            strcpy(the_text, &DAT_0071ca98);
            break;
        }
        MessageBoxA(handle, the_text, s_Grand_Prix_Manager_2_00715030, 0);
    }
LAB_005351d1:
    ;
}
