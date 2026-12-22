// MATCH: exact
// Oracle function at virtual address 0x0043d3a0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#include <windows.h>
#undef strcat

extern unsigned char DAT_00697439;
extern int DAT_0069c994;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
extern unsigned char DAT_00715080;
extern int DAT_00715090;
extern unsigned char DAT_00717054;
extern unsigned char DAT_00717058;
extern unsigned char DAT_00717078;
extern char s_GPM2MICP_INI_0071705c[];
extern char s_GPM_PATHS_00717080[];
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s__defaults_gcf_0071708c[];
extern char s_c__mps_gpm2_0071706c[];
extern char s_gptmp__tm_00717048[];
int FUN_00406e20(int param_1);
int FUN_0040b0a0(void);
int FUN_0040d760();
int FUN_00430b50(void);
int FUN_0043c3a0(void);
int FUN_0043dfa0(void);
int FUN_00440210(int param_1);
int FUN_004438b0(void);
int FUN_00443f30();
int FUN_00445730(void);
unsigned int FUN_00447e90(void);
int FUN_00448530(void);
int FUN_00449390(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004ac150(int param_1, char *param_2);
int strcat();

void FUN_0043d3a0(void)
{
#pragma pack(push, 1)
    struct {
        char * text3;
        char * text2;
        char * text1;
        CHAR local_cc [200];
    } _f;
#pragma pack(pop)

    switch(DAT_00715090) {
    case 0:
        FUN_00406e20(4);
        FUN_00430b50();
        DAT_00715080 = 0xff;
        FUN_0040d760();
        if (DAT_00697439 == 1) {
            FUN_0043c3a0();
            if (FUN_00447e90() == 1) {
                FUN_00448530();
            }
            else {
                FUN_0040b0a0();
            }
        }
        else {
            FUN_0040b0a0();
        }
        DAT_00697439 = 0;
        break;
    case 1:
        DAT_0069c994 = 0;
        FUN_00406e20(4);
        FUN_00449390();
        break;
    case 2:
        FUN_00406e20(4);
        FUN_00445730();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        FUN_00406e20(4);
        FUN_004ac150(1, s_gptmp__tm_00717048);
        FUN_00440210(DAT_00715090 - 2);
        break;
    case 8:
        FUN_00406e20(4);
        FUN_0043dfa0();
        break;
    case 9:
        if (FUN_004ac150(0x10, &DAT_00717054) == 0) {
            LoadStringA(DAT_006f7348, 0x3b86, &DAT_006dace0, 0xff);
            _f.text1 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.text1, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 10:
        if (FUN_004ac150(2, &DAT_00717058) == 0) {
            LoadStringA(DAT_006f7348, 0x2409, &DAT_006dace0, 0xff);
            _f.text2 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.text2, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 0xb:
        GetPrivateProfileStringA
            (s_GPM_PATHS_00717080, &DAT_00717078, s_c__mps_gpm2_0071706c, _f.local_cc, 200,
            s_GPM2MICP_INI_0071705c);
        strcat(_f.local_cc, s__defaults_gcf_0071708c);
        if (FUN_004ac150(0x10, _f.local_cc) == 0) {
            LoadStringA(DAT_006f7348, 0x3bad, &DAT_006dace0, 0xff);
            _f.text3 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.text3, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 0xc:
        FUN_00406e20(4);
        FUN_00443f30();
        break;
    case 0xd:
        FUN_004438b0();
        break;
    }
}
