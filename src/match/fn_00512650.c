// MATCH: exact
// Oracle function at virtual address 0x00512650.

extern unsigned char session_type;
extern int DAT_00695f00;
extern char ui_mode;
int FUN_00481250();
void restore_area();
void FUN_00482840();
void draw_text();
void show_area();

void FUN_00512650(int param_1)
{
    int pp;

    pp = 0x1b6;
    if (DAT_00695f00 == (int)FUN_00481250) {
        if (ui_mode == 0xb) {
            restore_area(0x23, pp, 0x87, 0x10);
            if (session_type == 2) {
                FUN_00482840(0x200, 0);
            }
            draw_text(param_1, 0x23, pp, 0);
            show_area(0x23, pp, 0x87, 0x12);
        }
    }
}
