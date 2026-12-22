// MATCH: exact
// Oracle function at virtual address 0x00448320.

extern char panel_text[];
extern int panel_control;
extern char DAT_00716258;
extern char DAT_00716259;
extern char DAT_0071625a;
extern int show_panel();
extern int close_panel();
extern int show_main_page();
extern int FUN_00448530();
extern int FUN_00450160();
extern int enable_control();
extern int atoi();

void FUN_00448320(void)
{
    switch (panel_control) {
    case 0:
        close_panel(4);
        FUN_00448530();
        show_main_page();
        return;
    case 1:
        if ((char)atoi((int)(panel_text + 0x96)) > 1) {
            DAT_00716258 = atoi((int)(panel_text + 0x96));
        }
        else {
            DAT_00716258 = 1;
        }
        DAT_00716259 = 0;
        enable_control(3, 0);
        show_panel(0);
        return;
    case 2:
        DAT_00716259 = 0;
        DAT_00716258 = 0;
        FUN_00450160(3, 0);
        show_panel(0);
        return;
    case 3:
        if ((char)atoi((int)(panel_text + 0x96)) > 1) {
            DAT_00716258 = atoi((int)(panel_text + 0x96));
        }
        else {
            DAT_00716258 = 1;
        }
        return;
    case 4:
        if ((char)atoi((int)(panel_text + 0x12c)) > 1) {
            DAT_0071625a = atoi((int)(panel_text + 0x12c));
        }
        else {
            DAT_0071625a = 1;
        }
        enable_control(6, 0);
        show_panel(0);
        return;
    case 5:
        DAT_0071625a = 0;
        FUN_00450160(6, 0);
        show_panel(0);
        return;
    case 6:
        if ((char)atoi((int)(panel_text + 0x12c)) > 1) {
            DAT_0071625a = atoi((int)(panel_text + 0x12c));
        }
        else {
            DAT_0071625a = 1;
        }
        return;
    }
}
