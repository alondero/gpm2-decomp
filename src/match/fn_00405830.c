// MATCH: exact
// Oracle function at virtual address 0x00405830.

extern unsigned char text_colour;
extern unsigned char DAT_006dfb10;
extern unsigned int DAT_006e5714;
extern unsigned int DAT_006e5718;
extern unsigned int _DAT_006dfb08;
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004097f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);

void FUN_00405830(int param_1, int param_2, int param_3, int param_4, unsigned int param_5)
{
    int local_c;
    int local_8;

    param_3 = param_3 - 2;
    param_4 = param_4 - 2;
    _DAT_006dfb08 = 0;
    DAT_006e5714 = param_1;
    DAT_006e5718 = param_2;
    FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    for (local_8 = 0; (local_8 + 0) < param_3; local_8 = local_8 + 1) {
        DAT_006e5714 = DAT_006e5714 + 0x20;
        FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    DAT_006e5714 = DAT_006e5714 + 0x20;
    FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    for (local_c = 0; local_c < param_4; local_c = local_c + 1) {
        _DAT_006dfb08 = 3;
        DAT_006e5714 = param_1;
        DAT_006e5718 = DAT_006e5718 + 0x20;
        FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
        _DAT_006dfb08 = 4;
        for (local_8 = 0; (local_8 + 0) < param_3; local_8 = local_8 + 1) {
            DAT_006e5714 = DAT_006e5714 + 0x20;
            FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
        }
        _DAT_006dfb08 = 5;
        DAT_006e5714 = DAT_006e5714 + 0x20;
        FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    }
    _DAT_006dfb08 = 6;
    DAT_006e5714 = param_1;
    DAT_006e5718 = DAT_006e5718 + 0x20;
    FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    _DAT_006dfb08 = 7;
    for (local_8 = 0; (local_8 + 0) < param_3; local_8 = local_8 + 1) {
        DAT_006e5714 = DAT_006e5714 + 0x20;
        FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    }
    _DAT_006dfb08 = 8;
    DAT_006e5714 = DAT_006e5714 + 0x20;
    FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    text_colour = 0xb;
    draw_centred_text(param_5, param_1 + ((param_3 + 2) * 0x20) / 2, param_2 + 8, 0);
    text_colour = 10;
}
