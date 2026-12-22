// MATCH: exact
// Oracle function at virtual address 0x0043b8a0.

#define WIN32_LEAN_AND_MEAN
#define DragAcceptFiles DragAcceptFiles_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef DragAcceptFiles
#undef strcat
#undef strcpy

extern unsigned char DAT_00697439;
extern unsigned char unsaved_changes;
extern unsigned char DAT_006b4700;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int DAT_00715000;
extern unsigned short _DAT_00716256;
extern char s__talk_2_wav_00717018[];
extern char s__talk_3_wav_00717024[];
extern char s__talk_4_wav__00717030[];
extern char s_dumgame_pcx_00717000[];
extern char s_talk_1_wav_0071700c[];
int __stdcall DragAcceptFiles(int, int);
int FUN_00401350(void);
int FUN_0040d7b0(void);
int load_backdrop(char *param_1, unsigned int param_2);
int FUN_0042bf40(void);
int FUN_0042cc20(void);
int FUN_0043bc70(void);
int draw_career_options_page(void);
int career_options_page_action(void);
int FUN_0043d790(void);
int stop_time_limit(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int FUN_004a3cf0(void);
int free_race_cars(void);
int random_music(void);
int close_windows(void);
int store_window(int param_1, unsigned int param_2);
unsigned int FUN_00504ca0(void);
int close_notice(void);
HCURSOR set_cursor(LPCSTR param_1);
int FUN_0050ab30(void);
int FUN_0050aba0(void);
int set_window_title(int param_1);
int strcat();
int strcpy();

void show_career_options_page(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        char local_d4[200];
        int local_c;
        int local_8;
    } frame;

    FUN_00504ca0();
    close_notice();
    set_window_title(0);
    if (DAT_00715000 != (HWND)0x0) {
        DestroyWindow(DAT_00715000);
    }
    DAT_00697439 = 1;
    stop_time_limit();
    close_windows();
    FUN_0050aba0();
    FUN_0050ab30();
    _DAT_00716256 = 0;
    unsaved_changes = 0;
    FUN_0040d7b0();
    FUN_0042cc20();
    FUN_0043d790();
    FUN_0042bf40();
    free_race_cars();
    FUN_004a3cf0();
    set_cursor(0x7f00);
    DragAcceptFiles(main_window, 1);
    load_backdrop(s_dumgame_pcx_00717000, 0x104);
    if (FUN_00401350() != 0) {
    }
    else {
        load_backdrop(&DAT_006b4700, 4);
        open_page(draw_career_options_page, career_options_page_action, FUN_0043bc70);
        frame.local_8 = 0x22;
        frame.local_c = 0x46;
        frame.local_c = frame.local_c + 8;
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(app_instance, 0x1130, &text_buffer, 0xff);
        frame.ii = (int)&text_buffer;
        add_control(1, frame.ii, frame.local_8, frame.local_c, 6, 0x71, 1, 0, 0);
        frame.local_c = frame.local_c + 0xe;
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(app_instance, 0x113c, &text_buffer, 0xff);
        frame.vv = (int)&text_buffer;
        add_control(2, frame.vv, frame.local_8, frame.local_c, 6, 0x6c, 1, 0, 0);
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(app_instance, 0x113d, &text_buffer, 0xff);
        frame.ff = (int)&text_buffer;
        add_control(3, frame.ff, frame.local_8, frame.local_c, 6, 0x73, 1, 0, 0);
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(app_instance, 0x3a9f, &text_buffer, 0xff);
        frame.ss = (int)&text_buffer;
        add_control(5, frame.ss, frame.local_8, frame.local_c, 6, 0x6b, 4, 0, 0);
        frame.local_c = frame.local_c + 0xe;
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(app_instance, 0x1131, &text_buffer, 0xff);
        frame.cc = (int)&text_buffer;
        add_control(2, frame.cc, frame.local_8, frame.local_c, 6, 0x6c, 2, 0, 0);
        store_window(0, main_window);
        show_page(0);
        random_music();
        strcpy(frame.local_d4, s_talk_1_wav_0071700c);
        strcat(frame.local_d4, s__talk_2_wav_00717018);
        strcat(frame.local_d4, s__talk_3_wav_00717024);
        strcat(frame.local_d4, s__talk_4_wav__00717030);
    }
}
