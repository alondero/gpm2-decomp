// MATCH: exact
// Oracle function at virtual address 0x004052d0.

extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006dfb08;

void FUN_004052d0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5)
{
    struct frame {
        int local_18;
        unsigned char *local_14;
        int cache_x;
        int cache_y;
        int local_8;
    } f;

    f.local_14 = (unsigned char *)DAT_006dd4f4;
    f.cache_x = param_1;
    f.cache_y = param_2;
    DAT_006dfb08 = param_5;
    if (param_2 == (param_4 + 0)) {
        if (param_3 < param_1) {
            f.local_18 = param_1;
            param_1 = param_3;
            param_3 = f.local_18;
        }
        f.local_8 = param_3 - param_1;
        f.local_14 += f.cache_y * 0x280 + f.cache_x;
        f.local_18 = 0;
        do {
            if (f.local_18 < 2) {
                *f.local_14 = (unsigned char)DAT_006dfb08;
            }
            f.local_14 = f.local_14 + 1;
            f.local_8 = f.local_8 - 1;
            f.local_18 = f.local_18 + 1;
            if (f.local_18 >= 4) {
                f.local_18 = 0;
            }
        } while (0 < f.local_8);
        goto function_end;
    }
    if (param_1 == (param_3 + 0)) {
        if (param_4 < param_2) {
            f.local_18 = param_2;
            param_2 = param_4;
            param_4 = f.local_18;
        }
        f.local_8 = param_4 - param_2;
        f.local_14 += f.cache_y * 0x280 + f.cache_x;
        f.local_18 = 0;
        do {
            if (f.local_18 < 2) {
                *f.local_14 = (unsigned char)DAT_006dfb08;
            }
            f.local_14 = f.local_14 + 0x280;
            f.local_8 = f.local_8 - 1;
            f.local_18 = f.local_18 + 1;
            if (f.local_18 >= 4) {
                f.local_18 = 0;
            }
        } while (0 < f.local_8);
        goto function_end;
    }
function_end:
    ;
}
