// MATCH: exact
// Oracle function at virtual address 0x0040ad20.

extern char DAT_00715074;
extern int DAT_00715408;
unsigned int FUN_00409c50(void);
int FUN_00409cf0(char param_1);
int menu_line_at_mouse(void);
int FUN_0040adf0(void);
int highlight_menu_line(int line);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_0040ad20(void)
{
    int iVar1;

    DAT_00715408 = menu_line_at_mouse();
    highlight_menu_line(DAT_00715408);
    if (DAT_00715408 == 9999) {
        iVar1 = FUN_00409c50();
        if ((iVar1 != 0) && (DAT_00715074 != iVar1)) {
            FUN_0040adf0();
            refresh_area(0, 0x14, 0x280, 0x10e);
            FUN_00409cf0(iVar1);
        }
    }
}
