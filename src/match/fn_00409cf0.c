// MATCH: exact
// Oracle function at virtual address 0x00409cf0.

extern unsigned char DAT_00692fac;
extern unsigned char DAT_006dc700;
extern unsigned char DAT_006e89ef;
extern char ui_mode;
extern char DAT_00715074;
extern int DAT_00715404;
extern int DAT_00715408;
unsigned int FUN_00409c50(void);
int FUN_0040a8e0(void);
int refresh_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00451550(void);

void FUN_00409cf0(char param_1)
{
    if (!(((ui_mode == 11) || (ui_mode == 2)) && ((DAT_00692fac & 1) != 1))) {
    }
    else {
        DAT_006dc700 = 0;
        FUN_00451550();
        if (param_1 == 0) {
            DAT_00715074 = FUN_00409c50();
        }
        else {
            DAT_00715074 = param_1;
        }
        if (DAT_00715074 == 0) {
        }
        else {
            DAT_00715404 = 9999;
            DAT_00715408 = 9999;
            if (ui_mode != 2) {
                DAT_006e89ef = ui_mode;
            }
            ui_mode = 2;
            FUN_0040a8e0();
            refresh_area(0, 0x14, 0x280, 0xdc);
        }
    }
}
