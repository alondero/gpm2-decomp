// MATCH: exact
// Oracle function at virtual address 0x00470100.

extern int DAT_0068039c;
extern int DAT_006803a0;
extern int DAT_006803a4;
extern int DAT_006803a8;
extern int DAT_006803ac;
extern int DAT_006803b0;
extern int DAT_006803c4;
extern char DAT_006803c9;
extern char DAT_006803d0[];
extern int page_handler;
extern int panel_handler;
extern int mouse_x;
extern int mouse_y;
extern char ui_mode;
extern int pressed_key;
extern int panel_control;
extern int active_control;
extern int label_letter_width(char);
extern int FUN_00406ec0();
extern int FUN_0044f520();
extern int FUN_00470270();
extern int FUN_00470430();
extern int strlen();

void FUN_00470100(void)
{
#pragma pack(push, 1)
    struct {
        int length;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if ((DAT_006803a0 + 0) <= mouse_x && (DAT_006803a8 + 0) >= mouse_x && DAT_006803a4 <= mouse_y && DAT_006803ac >= mouse_y) {
        _f.length = strlen((int)DAT_006803d0);
        _f.local_8 = DAT_006803b0;
        _f.local_4 = 0;
        DAT_0068039c = 0;
        while (_f.length-- >= 0 && _f.local_8 <= mouse_x) {
            DAT_0068039c = _f.local_4;
            _f.local_8 += label_letter_width(*(char *)(DAT_006803d0 + _f.local_4++));
        }
        FUN_00470430((int)DAT_006803d0, DAT_006803c4 | 7);
        DAT_006803c9 = 0;
    }
    else {
        if ((DAT_006803c4 & 0x10) != 0) {
            pressed_key = 0;
            FUN_00470270(1);
            if (ui_mode == 0xa) {
                if (panel_control != 0x270f) {
                    (*(int (*)())panel_handler)();
                    panel_control = 0x270f;
                }
                FUN_00406ec0();
            }
            else {
                if (active_control != 0x270f) {
                    (*(int (*)())page_handler)();
                    active_control = 0x270f;
                }
                FUN_0044f520();
            }
        }
    }
}
