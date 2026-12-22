// MATCH: exact
// Oracle function at virtual address 0x0040a840.

extern short DAT_006ba6e8;
extern short DAT_006ba6ea;
extern short DAT_006ba6ec;
extern short DAT_006ba6ee;
extern char DAT_006dc700;
extern char menu_mode;
extern char ui_mode;
extern int pressed_key;
extern int menu_line_shown;
extern int _DAT_00715400;
int FUN_0040adf0(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void close_menu(void)
{
    FUN_0040adf0();
    refresh_area((int)DAT_006ba6e8, (int)DAT_006ba6ea, (int)DAT_006ba6ec - (int)DAT_006ba6e8,
        (int)DAT_006ba6ee - (int)DAT_006ba6ea);
    DAT_006ba6e8 = 0xffff;
    DAT_006ba6ec = 0xffff;
    DAT_006ba6ea = 0xffff;
    DAT_006ba6ee = 0xffff;
    ui_mode = menu_mode;
    DAT_006dc700 = 1;
    _DAT_00715400 = 1;
    menu_line_shown = 9999;
    pressed_key = 0;
}
