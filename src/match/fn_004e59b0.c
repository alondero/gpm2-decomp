// MATCH: exact
// Oracle function at virtual address 0x004e59b0.

extern unsigned char DAT_005b4300;
extern unsigned short DAT_005b7960;
extern unsigned char DAT_005b7ae0;
extern unsigned char DAT_0071ac6c;
extern unsigned char DAT_0071ac70;
extern unsigned char DAT_0071ac74;
extern unsigned short _DAT_005b42f0;
extern unsigned short _DAT_005bb140;
extern unsigned short _DAT_005be7b0;
int FUN_004e5b00(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4);
unsigned int FUN_004e7850(int param_1, unsigned char param_2);

void FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3)
{
    switch(param_1) {
    case 0:
        DAT_005b7960 = 0;
        _DAT_005bb140 = 0;
        _DAT_005be7b0 = 0;
        _DAT_005b42f0 = 0;
        DAT_0071ac6c = 0;
        DAT_0071ac74 = 0;
        DAT_0071ac70 = 0;
        break;
    case 0x22:
        FUN_004e5b00(&DAT_005b7ae0, param_1, param_2, param_3);
        break;
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        FUN_004e5b00(&DAT_005b4300, param_1, param_2, param_3);
        break;
    default:
        if (FUN_004e7850(&DAT_005b4300, param_1) != 0) {
            FUN_004e5b00(&DAT_005b4300, param_1, param_2, param_3);
        }
        break;
    }
}
