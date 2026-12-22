// MATCH: exact
// Oracle function at virtual address 0x0043d3a0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#include <windows.h>
#undef strcat

extern unsigned char DAT_00697439;
extern int page_choice_1;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern int app_instance;
extern unsigned char DAT_00715080;
extern int panel_control;
extern unsigned char DAT_00717054;
extern unsigned char DAT_00717058;
extern unsigned char DAT_00717078;
extern char s_GPM2MICP_INI_0071705c[];
extern char s_GPM_PATHS_00717080[];
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s__defaults_gcf_0071708c[];
extern char s_c__mps_gpm2_0071706c[];
extern char s_gptmp__tm_00717048[];
int close_panel(int param_1);
int show_main_page(void);
int load_team_logo();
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
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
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

    switch(panel_control) {
    case 0:
        close_panel(4);
        FUN_00430b50();
        DAT_00715080 = 0xff;
        load_team_logo();
        if (DAT_00697439 == 1) {
            FUN_0043c3a0();
            if (FUN_00447e90() == 1) {
                FUN_00448530();
            }
            else {
                show_main_page();
            }
        }
        else {
            show_main_page();
        }
        DAT_00697439 = 0;
        break;
    case 1:
        page_choice_1 = 0;
        close_panel(4);
        FUN_00449390();
        break;
    case 2:
        close_panel(4);
        FUN_00445730();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        close_panel(4);
        FUN_004ac150(1, s_gptmp__tm_00717048);
        FUN_00440210(panel_control - 2);
        break;
    case 8:
        close_panel(4);
        FUN_0043dfa0();
        break;
    case 9:
        if (FUN_004ac150(0x10, &DAT_00717054) == 0) {
            LoadStringA(app_instance, 0x3b86, &text_buffer, 0xff);
            _f.text1 = &text_buffer;
            show_message(main_window, _f.text1, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 10:
        if (FUN_004ac150(2, &DAT_00717058) == 0) {
            LoadStringA(app_instance, 0x2409, &text_buffer, 0xff);
            _f.text2 = &text_buffer;
            show_message(main_window, _f.text2, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 0xb:
        GetPrivateProfileStringA
            (s_GPM_PATHS_00717080, &DAT_00717078, s_c__mps_gpm2_0071706c, _f.local_cc, 200,
            s_GPM2MICP_INI_0071705c);
        strcat(_f.local_cc, s__defaults_gcf_0071708c);
        if (FUN_004ac150(0x10, _f.local_cc) == 0) {
            LoadStringA(app_instance, 0x3bad, &text_buffer, 0xff);
            _f.text3 = &text_buffer;
            show_message(main_window, _f.text3, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 0xc:
        close_panel(4);
        FUN_00443f30();
        break;
    case 0xd:
        FUN_004438b0();
        break;
    }
}
