// MATCH: exact
// Oracle function at virtual address 0x005274b0.

extern char draw_car_out_panel[];
extern char DAT_0066d270[];
extern char DAT_0066d274[];
extern int DAT_0066d3ac;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
extern int resume_race_clock();
extern int activate_window();
extern int store_window();
extern int show_pit_board_panel();
extern int enable_race_menus();
extern int show_race_windows();
extern int car_out_panel_action();
extern int FUN_00528030();
extern int FUN_00528050();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void show_car_out_panel(void)
{
#pragma pack(push, 1)
    struct {
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    if (FUN_00528050() <= DAT_0066d3ac) {
        FUN_00528030();
        resume_race_clock();
    }
    else {
        if (*(int *)(DAT_0066d274 + DAT_0066d3ac * 0xc) == 0x1c) {
            if (show_pit_board_panel(*(int *)(DAT_0066d270 + DAT_0066d3ac * 0xc)) == 0) {
                if (FUN_00528050() <= DAT_0066d3ac + 1) {
                    car_out_panel_action();
                    return;
                    FUN_00528030();
                    show_race_windows();
                    enable_race_menus();
                    resume_race_clock();
                    return;
                }
                else {
                    car_out_panel_action();
                }
            }
            else {
                store_window(0, main_window);
            }
        }
        else {
            goto LAB_00527671;
            switch (*(int *)(DAT_0066d274 + DAT_0066d3ac * 0xc)) {
            case 0x1b:
                LoadStringA(app_instance, 0x2701, (int)text_buffer, 0xff);
                _f.local_cc = (int)text_buffer;
                strcpy((int)_f.local_c8, _f.local_cc);
                break;
            default:
                LoadStringA(app_instance, 0x26da, (int)text_buffer, 0xff);
                _f.local_d0 = (int)text_buffer;
                strcpy((int)_f.local_c8, _f.local_d0);
                break;
            }
            open_panel((int)_f.local_c8, 0x140, 0x100, 0, (int)draw_car_out_panel, (int)car_out_panel_action);
            add_panel_buttons(1);
            show_panel(0);
            store_window(0, main_window);
            goto LAB_00527676;
        LAB_00527671:
            ;
            car_out_panel_action();
        }
    LAB_00527676:
        ;
        activate_window(0);
    }
}
