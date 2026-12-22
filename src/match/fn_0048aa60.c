// MATCH: exact
// Oracle function at virtual address 0x0048aa60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645ddc;
extern short DAT_00647458;
extern short *DAT_0066d1b0;
extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
int FUN_0044d670(int a1, int a2, int a3, int a4);

#define CELL_OK(v) ((((v) >= 0x60) && ((v) <= 0x6d)) || (((v) == 0x70) || (((v) == 0x71) || (((v) == 0x72) || ((v) == 0x73)))))

void FUN_0048aa60(unsigned int param_1, unsigned int param_2)
{
#pragma pack(push, 1)
    struct {
        int flag9;
        int flag8;
        int flag7;
        int flag6;
        int flag5;
        int flag4;
        int flag3;
        int flag2;
        int flag1;
        int iVar2;
    } _f;
#pragma pack(pop)

    if (!((((param_1 < 400) && (2 < param_1)) && (2 < param_2)) && (param_2 < 400))) {
    }
    else {
        _f.iVar2 = param_2 * 0x280 + param_1;
        DAT_00645ddc = (unsigned short)*(unsigned char *)(_f.iVar2 + DAT_006b75f0);
        if (CELL_OK(DAT_00645ddc)) {
            _f.flag1 = 1;
        }
        else {
            _f.flag1 = 0;
        }
        if (_f.flag1) {
            *(unsigned char *)(_f.iVar2 + DAT_006b75f0) = 0x10;
            *(unsigned char *)(_f.iVar2 + DAT_006dd4f4) = 0xff;
            FUN_0044d670(param_1, param_2, param_1 + 2, param_2 + 2);
            *DAT_0066d1b0 = (unsigned short)param_1;
            DAT_0066d1b0 = DAT_0066d1b0 + 1;
            *DAT_0066d1b0 = (unsigned short)param_2;
            DAT_0066d1b0 = DAT_0066d1b0 + 1;
            DAT_00647458++;
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 - 1 + DAT_006b75f0))) {
            _f.flag2 = 1;
        }
        else {
            _f.flag2 = 0;
        }
        if (_f.flag2) {
            FUN_0048aa60(param_1 - 1, param_2);
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 + 1 + DAT_006b75f0))) {
            _f.flag3 = 1;
        }
        else {
            _f.flag3 = 0;
        }
        if (_f.flag3) {
            FUN_0048aa60(param_1 + 1, param_2);
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 - 0x280 + DAT_006b75f0))) {
            _f.flag4 = 1;
        }
        else {
            _f.flag4 = 0;
        }
        if (_f.flag4) {
            FUN_0048aa60(param_1, param_2 - 1);
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 + 0x280 + DAT_006b75f0))) {
            _f.flag5 = 1;
        }
        else {
            _f.flag5 = 0;
        }
        if (_f.flag5) {
            FUN_0048aa60(param_1, param_2 + 1);
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 - 0x281 + DAT_006b75f0))) {
            _f.flag6 = 1;
        }
        else {
            _f.flag6 = 0;
        }
        if (_f.flag6) {
            FUN_0048aa60(param_1 - 1, param_2 - 1);
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 + 0x281 + DAT_006b75f0))) {
            _f.flag7 = 1;
        }
        else {
            _f.flag7 = 0;
        }
        if (_f.flag7) {
            FUN_0048aa60(param_1 + 1, param_2 + 1);
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 - 0x27f + DAT_006b75f0))) {
            _f.flag8 = 1;
        }
        else {
            _f.flag8 = 0;
        }
        if (_f.flag8) {
            FUN_0048aa60(param_1 + 1, param_2 - 1);
        }
        if (CELL_OK(*(unsigned char *)(_f.iVar2 + 0x27f + DAT_006b75f0))) {
            _f.flag9 = 1;
        }
        else {
            _f.flag9 = 0;
        }
        if (_f.flag9) {
            FUN_0048aa60(param_1 - 1, param_2 + 1);
        }
    }
}
