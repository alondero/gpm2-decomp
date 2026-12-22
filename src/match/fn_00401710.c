// MATCH: exact
// Oracle function at virtual address 0x00401710.

#include "window.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern char app_title[];
extern char no_key_action[];
extern char draw_car_setup_page[];
extern char draw_tag_page[];
extern int activate_flag;
extern int chat_window;
extern int network_mode;
extern int movie_loops;
extern int current_music;
extern char music_is_paused;
extern char commentary_text[];
extern int sound_is_playing;
extern int restart_sound;
extern int page_right_click;
extern int page_draw;
extern unsigned short game_options;
extern int mouse_x;
extern int mouse_y;
extern int window_dc;
extern char text_buffer[];
extern int game_is_active;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int memory_dc;
extern int palette;
extern int window_handle;
extern unsigned char game_is_starting;
extern int shutting_down;
extern int pressed_key;
extern int message_box_state;
extern int page_is_opening;
extern int movie;
extern int current_window;
extern int chat_key;
extern int chat_key_is_on;
extern int chat_is_centred;
extern int menu_key_pressed();
extern int __stdcall movie_window_message(int, int, int, int);
extern int quit_game();
extern int run_timer();
extern int panel_mouse_down();
extern int panel_mouse_up();
extern int panel_mouse_move();
extern int panel_key_up();
extern int panel_key_down();
extern int lock_buffers();
extern int unlock_buffers();
extern int use_palette();
extern int advance_game();
extern int close_menu();
extern int menu_mouse_move();
extern int clear_screen();
extern int load_saved_game();
extern int ask_to_leave_race();
extern int load_backdrop();
extern int save_screen();
extern int show_message();
extern int switch_system_colours();
extern int show_page_busy();
extern int page_mouse_down();
extern int page_mouse_up();
extern int page_mouse_move();
extern int page_key_up();
extern int page_key_down();
extern int text_field_key();
extern int place_text_cursor();
extern int save_or_load();
extern int play_speech();
extern int pause_music();
extern int resume_music();
extern int sound_finished();
extern int pause_for_sound();
extern int draw_text_file();
extern int play_movie();
extern int hide_windows();
extern int show_windows();
extern int store_window();
extern int restore_window();
extern int centre_window();
extern int show_message_window();
extern int create_chat_window();
extern int chat_window_is_open();
extern int send_file();
extern int poll_serial_link();
extern int release_input();
extern int get_input_is_held();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
extern int __stdcall DragFinish(int);
extern int __stdcall DragQueryFileA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDesktopWindow(void);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int _stricmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();

int __stdcall main_window_message(int handle, int message, int wparam, int lparam)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int dc;
        int lparam;
        int rect_2;
        int local_144;
        int local_140;
        int local_13c;
        char rect[8];
        int local_130;
        int local_12c;
        int wparam;
        int local_124;
        char name[2];
        char local_11e[198];
        int i;
        int lparam_2;
        int dc_2;
        int result;
        int local_48;
        char paint[64];
        int lparam_3;
    } _f;
#pragma pack(pop)

    if (movie != 0 && movie_loops == 0) {
        return movie_window_message(handle, message, wparam, lparam);
    }
    switch (message & 0xffff) {
    case 0x200:
        if (handle == window_handle) {
            mouse_x = lparam & 0xffff;
            mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
            if (ui_mode == 0xa) {
                panel_mouse_move();
            }
            else {
                if (ui_mode == 0xb) {
                    page_mouse_move();
                }
                else {
                    if (ui_mode == 2) {
                        menu_mouse_move();
                    }
                }
            }
        }
        return 0;
    case 0x204:
        if (get_input_is_held() != 0) {
            return 0;
        }
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        (*(int (*)())page_right_click)();
        return 0;
    case 0x44:
        if (network_mode == 0x63 || network_mode == 1) {
            poll_serial_link();
        }
        break;
    case 0x233:
        _f.wparam = wparam;
        DragQueryFileA(_f.wparam, 0, (int)_f.name, 0xc8);
        _f.local_124 = strlen((int)_f.name) - 4;
        if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".csu") == 0) {
            if (page_draw == (int)draw_car_setup_page) {
                save_or_load(0x200, (int)_f.name);
                show_page_busy(0);
            }
            else {
                LoadStringA(app_instance, 0x3b02, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                show_message(main_window, _f.text, app_title, 0);
            }
        }
        else {
            if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".pcx") == 0) {
                load_backdrop((int)_f.name, 0);
                if (page_draw == (int)draw_tag_page) {
                    save_screen();
                    send_file(0xfe, (int)_f.name, 0xfd);
                }
                else {
                    save_screen();
                }
            }
            else {
                if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".fli") == 0) {
                    play_movie((int)_f.name, "NULL", 0xa, 0x9b, 0x7e, 0, (int)no_key_action);
                }
                else {
                    if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".wav") == 0) {
                        strcpy((int)commentary_text, (int)_f.name);
                        _f.local_48 = strchr((int)commentary_text, 0);
                        *(char *)(_f.local_48) = 0x21;
                        _f.local_48++;
                        *(char *)(_f.local_48) = 0;
                        for (_f.i = 0; _f.i < 0x14; _f.i++) {
                            *(char *)(commentary_text + _f.i) = *(char *)((commentary_text + 16) + _f.i);
                        }
                        current_music = 0;
                        play_speech(0x32, 0);
                    }
                    else {
                        if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".txt") == 0 || _stricmp((int)(&((char *)&_f)[_f.local_124 + 0x3a]), ".c") == 0) {
                            clear_screen(0xb);
                            draw_text_file((int)_f.name, 0xa, 0xa, 0, 0xa);
                        }
                        else {
                            if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".cht") == 0) {
                            }
                            else {
                                load_saved_game((int)_f.name);
                            }
                        }
                    }
                }
            }
        }
        DragFinish(_f.wparam);
        break;
    case 0x48:
        switch ((unsigned int)wparam) {
        case 1:
            return -1;
        case 2:
        case 3:
            return 0;
        }
        break;
    case 0x202:
        if (get_input_is_held() != 0) {
            return 0;
        }
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        switch (ui_mode) {
        case 2:
            advance_game(0xd);
            break;
        case 0xb:
            page_mouse_up();
            break;
        case 0xa:
            panel_mouse_up();
            break;
        }
        return 0;
    case 0x201:
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        if (get_input_is_held() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 2:
            advance_game(0);
            break;
        case 0xc:
            place_text_cursor();
            break;
        case 0xb:
            page_mouse_down();
            break;
        case 0xa:
            panel_mouse_down();
            break;
        }
        return 0;
    case 0x102:
        return 0;
    case 0x101:
        if (get_input_is_held() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 0xa:
            panel_key_up();
            break;
        case 0xb:
            page_key_up();
            break;
        }
        return 0;
    case 0x100:
        if (get_input_is_held() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 0xc:
            pressed_key = wparam;
            text_field_key();
            break;
        case 2:
            if (wparam != 0) {
                advance_game(wparam);
            }
            break;
        case 0xb:
            pressed_key = wparam;
            page_key_down();
            break;
        case 0xa:
            pressed_key = wparam;
            panel_key_down();
            break;
        }
        if (network_mode != 0 && chat_key_is_on != 0 && chat_key == wparam) {
            if (chat_window_is_open() == 0) {
                create_chat_window();
            }
            if (chat_is_centred != 0) {
                centre_window(chat_window, main_window);
            }
            BringWindowToTop(chat_window);
            pressed_key = 0;
        }
        return 0;
    case 1:
        app_instance = *(int *)(lparam + 4);
        GetWindowRect(handle, (int)&_f.rect_2);
        GetWindowRect(GetDesktopWindow(), (int)_f.rect);
        if (_f.local_130 > 0x280) {
            _f.local_12c -= 0x26;
        }
        MoveWindow(handle, _f.local_130 - 0x280 >> 1, _f.local_12c - (_f.local_13c - _f.local_144) >> 1, _f.local_140 - _f.rect_2, _f.local_13c - _f.local_144, 0);
        if (message_box_state == 1) {
            _f.lparam = lparam;
            if (*(int *)(_f.lparam + 0x14) < 0x258) {
                *(int *)(_f.lparam + 0x14) = 0xc8;
            }
        }
        return 0;
    case 0x3b9:
        if (wparam == 1) {
            sound_is_playing = 0;
        }
        sound_finished(lparam & 0xffff);
        break;
    case 0x113:
        run_timer(wparam);
        return 0;
    case 0x14:
        return 0;
    case 6:
        if (game_is_starting == 1 || page_is_opening != 0) {
            return 0;
        }
        switch (message_box_state) {
        default:
            if (wparam == 1 || wparam == 2) {
                restore_window(0);
                SetFocus(handle);
            }
            else {
                if (handle == window_handle) {
                    store_window(0, main_window);
                    window_handle = 0;
                    current_window = 0;
                }
            }
            break;
        }
        break;
    case 0x112:
        if (menu_key_pressed(lparam, wparam) != 0) {
            break;
        }
        else {
            return 0;
        }
        break;
    case 0x1c:
        activate_flag = wparam;
        if (activate_flag == 0) {
            game_is_active = 0;
            hide_windows();
            if (ui_mode == 2) {
                close_menu();
            }
            if ((game_options & 1) != 0) {
                pause_music();
                sound_is_playing = 1;
            }
            unlock_buffers();
        }
        else {
            if (game_is_starting == 0) {
                show_windows();
            }
            lock_buffers();
            SetFocus(main_window);
            if (shutting_down == 0) {
                switch_system_colours(activate_flag);
                if (palette != 0) {
                    _f.dc = GetDC(handle);
                    use_palette(_f.dc, palette, 0);
                    ReleaseDC(handle, _f.dc);
                }
            }
            if ((game_options & 1) != 0 && music_is_paused == 1) {
                sound_is_playing = 0;
                restart_sound = 0;
                current_music = 0;
                pause_for_sound("ACTIVATEAPP");
                resume_music();
            }
            game_is_active = 1;
        }
        break;
    case 5:
        if (wparam == 1) {
            hide_windows();
        }
        return 0;
    case 2:
        quit_game();
        release_input();
        return 0;
    case 0x10:
        if (ui_mode == 2) {
            close_menu();
        }
        ask_to_leave_race();
        return 0;
    case 0x311:
        if (handle == wparam) {
            break;
        }
    case 0x46:
        _f.lparam_3 = lparam;
        break;
    case 0x24:
        _f.lparam_2 = lparam;
        *(int *)(_f.lparam_2 + 0x18) = 0x280;
        *(int *)(_f.lparam_2 + 0x20) = *(int *)(_f.lparam_2 + 0x18);
        *(int *)(_f.lparam_2 + 0x1c) = 0x1e0;
        *(int *)(_f.lparam_2 + 0x24) = *(int *)(_f.lparam_2 + 0x1c);
        return 0;
    case 0x30f:
        _f.dc_2 = GetDC(handle);
        _f.result = use_palette(window_dc, palette, 0);
        ReleaseDC(handle, _f.dc_2);
        if (_f.result != 0) {
            InvalidateRect(handle, 0, 1);
        }
        return _f.result;
    case 0xf:
        _f.dc_2 = BeginPaint(handle, (int)_f.paint);
        if (palette != 0) {
            use_palette(_f.dc_2, palette, 0);
        }
        if (memory_dc != 0) {
            WinGBitBlt(window_dc, 0, 0, 0x280, 0x1cc, windows[0].memory_dc, 0, 0);
        }
        EndPaint(handle, (int)_f.paint);
        return 0;
    case 0x46b:
        _f.title = strchr(lparam, 0) + 1;
        show_message_window(lparam, _f.title);
        free(lparam);
        return 0;
    case 0x84:
        ;
    case 0x85:
        ;
    }
    return DefWindowProcA(handle, message & 0xffff, wparam, lparam);
}
