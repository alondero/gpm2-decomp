// MATCH: exact
// Oracle function at virtual address 0x00401000.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#define srand srand_hidden
#define strcpy strcpy_hidden
#define time time_hidden
#include <windows.h>
#include <time.h>
#undef WinGGetDIBPointer
#undef srand
#undef strcpy
#undef time

extern unsigned int DAT_0058aa10;
extern unsigned char race_page_open;
extern unsigned int class_instance;
extern unsigned int window_dc;
extern unsigned int save_to_load;
extern unsigned int framebuffer;
extern unsigned int DAT_006dfa20;
extern unsigned char DAT_006e8f00;
extern unsigned int main_window;
extern unsigned int memory_dc;
extern unsigned char DAT_00715004;
extern unsigned int old_bitmap;
extern unsigned int _DAT_006dc710;
extern char s_APPICON_007150f8[];
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_This_program_will_not_run_at_the_007150a0[];
int set_dib_colours(void);
LRESULT main_window_message();
int use_game_palette(void);
int load_common_pictures(void);
int find_game_folder(void);
unsigned int allocate_buffers(void);
int find_media_folder(void);
int load_shading_maps(void);
int clear_screen(void);
int set_default_options(void);
int prepare_game_data(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int clear_system_palette(void);
HDC create_memory_dc(void);
int return_to_game_folder(void);
int register_window_class(void);
int store_window(int window, unsigned int handle);
int restore_window(int window);
int set_up_main_window_entry(void);
char start_link(unsigned int instance, unsigned int handle, unsigned int param_3);
int __stdcall WinGGetDIBPointer(int, int);
int srand();
int strcpy();
int time();

unsigned int start_game(HINSTANCE instance, int previous_instance, int show_command, char *text)
{
    struct {
        int caps;
        int dib_copy;
        int caption_height;
        int window_height;
        int half_height;
        int dib_address;
        int half_width;
        WNDCLASSA window_class;
        HGDIOBJ object;
        HDC dc;
        int border_height;
    } f;

    DAT_00715004 = 1;
    _DAT_006dc710 = 0;
    if (*text != 0) {
        save_to_load = 1;
        strcpy((char *)((int *)&_DAT_006dc710 + 2), text);
    }
    else {
        save_to_load = 0;
    }
    class_instance = instance;
    f.dc = GetDC((HWND)0x0);
    if (f.dc != (HDC)0x0) {
        f.caps = GetDeviceCaps(f.dc, 0x26) & 0x100;
        ReleaseDC((HWND)0x0, f.dc);
        if (f.caps == 0) {
            MessageBoxA((HWND)0x0, s_This_program_will_not_run_at_the_007150a0,
                s_Grand_Prix_Manager_2_00715030, 0);
            return 0;
        }
    }
    if (previous_instance == 0) {
        f.window_class.hCursor = LoadCursorA((HINSTANCE)0x0, (LPCSTR)0x7f00);
        f.window_class.hIcon = LoadIconA(instance, s_APPICON_007150f8);
        f.window_class.lpszMenuName = (LPCSTR)0x0;
        f.window_class.lpszClassName = s_Grand_Prix_Manager_2_00715030;
        f.window_class.hbrBackground = (HBRUSH)0x6;
        f.window_class.hInstance = instance;
        f.window_class.style = 0x1003;
        f.window_class.lpfnWndProc = (void *)main_window_message;
        f.window_class.cbWndExtra = 0;
        f.window_class.cbClsExtra = 0;
        if ((unsigned int)RegisterClassA(&f.window_class) == 0) {
            return 0;
        }
    }
    f.half_width = GetSystemMetrics(0) / 2;
    f.half_height = GetSystemMetrics(1) / 2;
    if (allocate_buffers() == 0) {
        return 0;
    }
    f.border_height = GetSystemMetrics(6);
    f.caption_height = GetSystemMetrics(4);
    f.window_height = f.border_height * 2 + f.caption_height + 0x1ca;
    main_window = CreateWindowExA(0, s_Grand_Prix_Manager_2_00715030, s_Grand_Prix_Manager_2_00715030
        , 0xa0000, -0x80000000, -0x80000000, 0x280,
        f.window_height, (HWND)0x0, (HMENU)0x0, instance,
        (LPVOID)0x0);
    window_dc = GetDC(main_window);
    ShowWindow(main_window, show_command);
    memory_dc = create_memory_dc();
    DAT_006dfa20 = memory_dc;
    f.object = SelectObject(memory_dc, old_bitmap);
    SelectObject(memory_dc, f.object);
    framebuffer = WinGGetDIBPointer(f.object, &DAT_006e8f00);
    DAT_0058aa10 = framebuffer;
    f.dib_copy = DAT_0058aa10;
    f.dib_address = (int)&DAT_0058aa10;
    clear_screen(10);
    clear_system_palette();
    use_game_palette();
    set_dib_colours();
    clear_screen(10);
    if (find_media_folder() == 0) {
        return 0;
    }
    store_window(0, main_window);
    find_game_folder();
    return_to_game_folder();
    load_common_pictures();
    set_default_options();
    race_page_open = 1;
    srand(time((time_t *)0x0));
    register_window_class();
    store_window(0, main_window);
    restore_window(0);
    set_up_main_window_entry();
    show_area(0, 0, 0x280, 0x1cc);
    prepare_game_data();
    load_shading_maps();
    DAT_00715004 = 0;
    start_link(instance, main_window, s_Grand_Prix_Manager_2_00715030);
    SetFocus(main_window);
    return 1;
}
