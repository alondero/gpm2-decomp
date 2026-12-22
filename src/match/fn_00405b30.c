// MATCH: exact
// Oracle function at virtual address 0x00405b30.

extern unsigned int DAT_006be6f0;
extern unsigned int DAT_006be6f4;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8eec;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_006e9330;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_006f7374;
extern unsigned char DAT_00713d00;
extern unsigned int DAT_00715088;
extern unsigned int DAT_0071508c;
extern unsigned int DAT_00715090;
extern unsigned int DAT_00715094;
extern unsigned char DAT_007153fc;
extern unsigned int DAT_0071b33c;
extern unsigned int _DAT_006e8b00;
int FUN_00407980(void);
int FUN_00408280(unsigned int param_1);
int FUN_00411bf0(unsigned char *param_1);
int FUN_00451550(void);
int FUN_004f50e0(int param_1);
int strcpy();

void FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6)
{
    if (DAT_0071b33c != 0) {
        FUN_004f50e0(0);
    }
    FUN_00451550();
    _DAT_006e8b00 = (unsigned int)(unsigned char)DAT_007153fc;
    DAT_00715088 = 0;
    DAT_0071508c = 0;
    DAT_00715094 = 0;
    DAT_00715090 = 9999;
    DAT_006be6f0 = param_5;
    DAT_006be6f4 = param_6;
    strcpy(&DAT_00713d00, param_1);
    FUN_00411bf0(&DAT_00713d00);
    DAT_006f734c = param_2 & 0xffe0;
    DAT_006e9330 = param_3 & 0xffe0;
    if ((param_4 & 2) != 0) {
        DAT_006e8eec = 0x28;
    }
    else {
        if ((param_4 & 4) != 0) {
            DAT_006e8eec = 600 - DAT_006f734c;
        }
        else {
            DAT_006e8eec = 0x280 - DAT_006f734c >> 1;
        }
    }
    DAT_006be744 = 0x32;
    if ((param_4 & 1) != 0) {
        DAT_006e8eec = 0x10;
        DAT_006be744 = 0x20;
        DAT_006f734c = 0x260;
        DAT_006e9330 = 0x1a0;
    }
    DAT_006f7374 = DAT_006dc704;
    FUN_00407980();
    DAT_006e8ef0 = 10;
    if ((param_4 & 8) != 0) {
        DAT_0071508c = DAT_0071508c | 8;
    }
    else {
        FUN_00408280(1);
    }
}
