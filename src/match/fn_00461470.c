// MATCH: exact
// Oracle function at virtual address 0x00461470.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994[];
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069eb5a;
extern unsigned char DAT_006dace0;
extern unsigned short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00461470(void)
{
    struct {
        int cache_inner;
        int cache_outer;
        int y;
        int index;
        int string_id;
        int colour;
    } f;

    f.index = 0;
    f.y = 0x32;
    f.string_id = 0x1cca;
    FUN_0044ad40(2, DAT_00715088 - 1, 1);
    LoadStringA(DAT_006f7348, 0x1cdc, &DAT_006dace0, 0xff);
    f.cache_outer = (int)&DAT_006dace0;
    FUN_00406de0(f.cache_outer, 0x14, 0x1e, 0, 0xdc);
    for (; f.index < 6; f.index = f.index + 1) {
        if ((&DAT_0069eb5a)[(int)(short)DAT_006dc7e0 * 0xe78 + f.index] == 2) {
            if (f.index == (int)(DAT_0069c994[0] + 0)) {
                f.colour = 0xdc;
            }
            else {
                f.colour = 0xb;
            }
            LoadStringA(DAT_006f7348, f.string_id, &DAT_006dace0, 0xff);
            f.cache_inner = (int)&DAT_006dace0;
            FUN_00406de0(f.cache_inner, 0x14, f.y, 0, f.colour);
            f.y = f.y + 0x12;
        }
        f.string_id = f.string_id + 1;
    }
    if (f.y == 0x32) {
        DAT_0069c998 = 1;
    }
}
