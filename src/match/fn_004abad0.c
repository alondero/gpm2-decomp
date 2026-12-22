// MATCH: exact
// Oracle function at virtual address 0x004abad0.

extern int DAT_00638ba8;
extern unsigned char DAT_006adb20;
int FUN_004b4010(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int rand();

void FUN_004abad0(void)
{
    struct frame {
        int valid;
        int other_count;
        int table_count;
        int index;
        int active_count;
        int table [39];
    } f;

    f.active_count = 0;
    f.table_count = 0;
    f.other_count = 0;
    for (f.index = 0; f.index < 0x27; f.index++) {
        if ((*(unsigned char *)(f.index * 0x606 + 0x514 + DAT_00638ba8) == '') ||
            (*(unsigned char *)(f.index * 0x606 + 0x514 + DAT_00638ba8) == '')) {
            f.valid = 1;
        }
        else {
            f.valid = 0;
        }
        if (f.valid == 0) {
            goto scan_bottom;
        }
        f.active_count++;
        if (*(short *)(f.index * 0x606 + 6 + DAT_00638ba8) == 0x82) {
            f.table[f.table_count] =
                (int)(char)(&DAT_006adb20)[*(short *)(f.index * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
            f.table_count++;
        }
        else {
            f.other_count++;
        }
    scan_bottom:
        ;
    }
    if (1 < f.table_count) {
        if (7 < f.table_count) {
            if ((rand() * 3) / 0x7fff == 0) {
                f.index = (rand() * 3) / 0x7fff;
                FUN_004b4010(0x42, 0, 3, f.table[f.index], f.table[f.index + 1], f.table[f.index + 2], 0);
            }
            else {
                FUN_004b4010(0x42, 0, 2, f.other_count, 0, 0, 0);
            }
        }
        else {
            FUN_004b4010(0x42, 0, 1, f.table_count, 0, 0, 0);
        }
    }
}
