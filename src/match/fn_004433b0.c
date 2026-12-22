// MATCH: exact
// Oracle function at virtual address 0x004433b0.

extern int panel_y;
extern int panel_x;
extern char ui_mode;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int text_width(int param_1, unsigned int param_2);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_004433b0(unsigned int param_1, int param_2, int param_3, int param_4, unsigned int param_5)
{
    struct {
        int kk;
        int result;
    } s;

    s.result = text_width(param_1, param_5);
    s.kk = 0x10;
    if (ui_mode == '\n') {
        param_2 = param_2 + panel_x;
        param_3 = param_3 + panel_y;
        FUN_00427b70(param_2, param_3, param_4, s.kk, 0xe);
    }
    else {
        restore_area(param_2, param_3, param_4, s.kk);
    }
    param_4 = param_4 < s.result ? s.result : param_4;
    draw_text(param_1, param_2, param_3, param_5);
    goto end;
end:
    ;
}
