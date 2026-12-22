// MATCH: exact
// Oracle function at virtual address 0x0041c8d0.

extern short page_context;
extern char page_text[];
extern char DAT_0069d25e[];
extern char DAT_0069d268[];
extern char DAT_0069eee4[];
extern char DAT_006ac4fc[];
extern char DAT_006ac506[];
extern char DAT_006ad16c[];
extern char DAT_006ad176[];
extern char unsaved_changes;
extern char DAT_006b3d4c[];
extern char DAT_006b3d56[];
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern short current_year;
extern int active_control;
extern int advance_game();
extern int FUN_00412a40();
extern int FUN_0041b640();
extern int FUN_0041d550();
extern int FUN_0041db30();
extern int FUN_0041dcd0();
extern int FUN_0041de80();
extern int FUN_0041e2a0();
extern int FUN_0041e790();
extern int show_recruitment_panel();
extern int FUN_00428040();
extern int refresh_area();
extern int show_message();
extern int FUN_00450770();
extern int icon_bar_action();
extern int FUN_0046f7d0();
extern int FUN_004c1620();
extern int FUN_004c18f0();
extern int FUN_004c1b80();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atol();
extern int sprintf();

void staff_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 1;
    switch (active_control) {
    case -1:
        FUN_0041b640();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        FUN_0046f7d0(1, 5);
        return;
    case 0:
        if (page_context == 0xa) {
        }
        else {
            advance_game(0);
        }
        return;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        switch (staff_kind) {
        case 4:
            if (*(int *)(DAT_006b3d56 + page_subject * 0x4c + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_006b3d56 + page_subject * 0x4c + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        case 5:
            if (*(int *)(DAT_006ac506 + page_subject * 0x4c + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_006ac506 + page_subject * 0x4c + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        case 6:
            if (*(int *)(DAT_006ad176 + page_subject * 0x4c + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_006ad176 + page_subject * 0x4c + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        case 7:
            if (*(int *)(DAT_0069d268 + page_subject * 0x4e + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_0069d268 + page_subject * 0x4e + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
        switch (staff_kind) {
        case 4:
            if (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xa - active_control) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xa - active_control) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xa - active_control) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        case 7:
            if (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xa - active_control) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        }
        return;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
        switch (staff_kind) {
        case 4:
            if (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xf - active_control) * 2) > 0) {
                if (FUN_0041de80(player_team, staff_kind) == 1) {
                    FUN_00450770();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    _f.local_d0 = (int)title_buffer;
                    LoadStringA(app_instance, 0x1934, (int)text_buffer, 0xff);
                    _f.local_d4 = (int)text_buffer;
                    show_message(main_window, _f.local_d4, _f.local_d0, 0x30);
                }
                else {
                    FUN_004c18f0(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xf - active_control) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xf - active_control) * 2) > 0) {
                if (FUN_0041de80(player_team, staff_kind) == 2) {
                    FUN_00450770();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    _f.local_d8 = (int)title_buffer;
                    LoadStringA(app_instance, 0x1936, (int)text_buffer, 0xff);
                    _f.local_dc = (int)text_buffer;
                    show_message(main_window, _f.local_dc, _f.local_d8, 0x30);
                }
                else {
                    FUN_004c1b80(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xf - active_control) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xf - active_control) * 2) > 0) {
                if (FUN_0041de80(player_team, staff_kind) == 3) {
                    FUN_00450770();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    _f.local_e0 = (int)title_buffer;
                    LoadStringA(app_instance, 0x1937, (int)text_buffer, 0xff);
                    _f.local_e4 = (int)text_buffer;
                    show_message(main_window, _f.local_e4, _f.local_e0, 0x30);
                }
                else {
                    FUN_004c1620(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xf - active_control) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        case 7:
            if (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xf - active_control) * 2) > 0) {
                if (FUN_0041de80(player_team, staff_kind) == 1) {
                    FUN_00450770();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    _f.local_e8 = (int)title_buffer;
                    LoadStringA(app_instance, 0x1938, (int)text_buffer, 0xff);
                    _f.local_ec = (int)text_buffer;
                    show_message(main_window, _f.local_ec, _f.local_e8, 0x30);
                }
                else {
                    unsaved_changes = 1;
                    (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xf - active_control) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        }
        return;
    case 0x11:
        FUN_0041e790(staff_kind, page_subject, 2);
    case 0x10:
        FUN_00412a40();
        return;
    case 0x12:
        _f.local_4 = 1;
        if (*(unsigned char *)(DAT_0069eee4 + player_team * 0xe78 + (staff_kind - 4) * 0x34) == 0x21) {
            _f.local_4 = 0;
        }
        if (_f.local_4 == 1) {
            LoadStringA(app_instance, 0x2008, (int)text_buffer, 0xff);
            _f.local_f0 = (int)text_buffer;
            sprintf((int)_f.local_cc, _f.local_f0, current_year + 1);
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            _f.local_f4 = (int)title_buffer;
            show_message(main_window, (int)_f.local_cc, _f.local_f4, 0);
        }
        else {
            show_recruitment_panel();
        }
        return;
    default:
        icon_bar_action();
        return;
    }
}
