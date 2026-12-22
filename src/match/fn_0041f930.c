// MATCH: exact
// Oracle function at virtual address 0x0041f930.

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char title_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int close_panel();
extern int show_driver_offer_page();
extern int show_staff_offer_page();
extern int show_area();
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0041f930(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (param_1 != 0) {
        if (staff_kind == 8) {
            show_driver_offer_page();
        }
        else {
            page_choice_1 += page_choice_2;
            close_panel(4);
            show_staff_offer_page();
        }
    }
    else {
        show_area(0, 0, 0x280, 0x1cc);
        LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
        _f.local_4 = (int)title_buffer;
        LoadStringA(app_instance, 0x3aa3, (int)text_buffer, 0xff);
        _f.local_8 = (int)text_buffer;
        show_message(main_window, _f.local_8, _f.local_4, 0);
    }
}
