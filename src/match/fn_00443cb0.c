// MATCH: exact
// Oracle function at virtual address 0x00443cb0.

extern char DAT_00692f9c[];
extern unsigned char DAT_006973d8;
extern char DAT_006973d9;
extern char DAT_006973f0[];
extern int DAT_0069c8fc;
extern char DAT_0069cf0e[];
extern char DAT_006ac440[];
extern char DAT_006b65f0[];
extern char DAT_006b6604[];
extern char DAT_006e574c[];
extern char ui_mode;
extern char DAT_00715080;
extern int panel_control;
extern int active_control;
struct block_148 { char bytes[148]; };
extern int FUN_0043cf50();
extern int FUN_004428f0();
extern int FUN_00443bd0();
extern int show_area();
extern int restore_area();

void FUN_00443cb0(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_006973d8;
    _f.local_c = _f.local_4 % 5 * 0x51 + 0x21;
    _f.local_10 = (_f.local_4 / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 2:
        for (_f.local_4 = 0; _f.local_4 < 0x10; _f.local_4++) {
            *(short *)(DAT_0069cf0e + _f.local_4 * 2) = *(int *)(DAT_006973f0 + _f.local_4 * 4);
        }
    case 1:
        *(struct block_148 *)DAT_006ac440 = *(struct block_148 *)(DAT_006b65f0 + *(short *)DAT_0069cf0e * 0x94);
        DAT_00715080 = 0xff;
        FUN_0043cf50();
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_14 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_14 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_14 == 1) {
            _f.local_8 = DAT_0069c8fc;
            DAT_0069c8fc = active_control - 0x17;
            if (((&DAT_0069c8fc)[0] + 0) != _f.local_8) {
                FUN_00443bd0(_f.local_8, 1);
                FUN_00443bd0(DAT_0069c8fc, 1);
                restore_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
                show_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
                DAT_006973d8 = *(char *)(DAT_0069cf0e + DAT_0069c8fc * 2);
                DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
                FUN_004428f0(1);
            }
        }
        else {
            restore_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
            DAT_006973d8 = active_control - 3;
            DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
            *(short *)(DAT_0069cf0e + DAT_0069c8fc * 2) = DAT_006973d8;
            FUN_004428f0(1);
            FUN_00443bd0(DAT_0069c8fc, 1);
            show_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
        }
        return;
    case 0:
        ;
    }
}
