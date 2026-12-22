// MATCH: exact
// Oracle function at virtual address 0x00406e20.

extern int panel_y;
extern char text_colour;
extern char DAT_006e8b00;
extern int panel_x;
extern char ui_mode;
extern char panel_flags;
extern char DAT_007153fc;
int FUN_00407980(void);
int FUN_00408280(unsigned int param_1);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00406e20(int param_1)
{
    if (ui_mode != '\n') {
    }
    else {
        if ((param_1 & 8) == 0) {
            if (((panel_flags & 8) == 8) == 0) {
                FUN_00408280(2);
            }
        }
        ui_mode = 11;
        text_colour = 10;
        FUN_00407980();
        panel_x = 0;
        panel_y = 0;
        (*(unsigned char *)((char *)&DAT_007153fc + 0)) = DAT_006e8b00;
        if ((param_1 & 4) == 0) {
            FUN_0044d670(0, 0, 0x280, 0x1cb);
        }
    }
}
