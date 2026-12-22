// MATCH: exact
// Oracle function at virtual address 0x004f36f0.

extern unsigned int DAT_005b0220;
extern unsigned char panel_text;
extern int panel_control;
extern unsigned char DAT_0071b2f8;
extern unsigned char DAT_0071b2fc;
extern unsigned char DAT_0071b300;
int draw_panel_control(int control, int flags);
int close_panel(int flags);
int FUN_004f3660(unsigned int redraw);
int FUN_004f38d0(void);
int FUN_004f3d40(void);
int FUN_004f4190(void);
int FUN_004f4600(void);
int atoi();
int sprintf();

void supplier_offer_panel_action(void)
{
    int entered;

    switch(panel_control) {
    case 0:
        close_panel(0);
        break;
    case 1:
        switch(DAT_005b0220) {
        case 1:
            FUN_004f38d0();
            break;
        case 2:
            FUN_004f3d40();
            break;
        case 3:
            FUN_004f4190();
            break;
        case 4:
            FUN_004f4600();
            break;
        }
        break;
    case 2:
        entered = atoi(&panel_text + 0xc8);
        if (entered < 100) {
            sprintf(&panel_text + 0xc8, &DAT_0071b2f8, entered + 1);
            draw_panel_control(4, 0);
            FUN_004f3660(1);
        }
        break;
    case 3:
        entered = atoi(&panel_text + 0xc8);
        if (1 < entered) {
            sprintf(&panel_text + 0xc8, &DAT_0071b2fc, entered - 1);
            draw_panel_control(4, 0);
            FUN_004f3660(1);
        }
        break;
    case 4:
        entered = atoi(&panel_text + 0xc8);
        entered = (entered < 100 ? entered : 100) > 1 ? (entered < 100 ? entered : 100) : 1;
        sprintf(&panel_text + 0xc8, &DAT_0071b300, entered);
        draw_panel_control(4, 0);
        FUN_004f3660(1);
        break;
    }
}
