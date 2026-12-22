// MATCH: exact
// Oracle function at virtual address 0x004159b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c998;
extern unsigned char DAT_006b7588;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00715088;
int FUN_00406de0();
unsigned char * FUN_004087b0(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_004159b0(void)
{
    struct {
        int cache2;
        int cache1;
        int loop;
        int x;
        int result;
    } f;

    f.loop = 0;
    f.x = 0x6e;
    FUN_0044ad40(1, DAT_00715088 - 1, 1);
    for (; f.loop < 3; f.loop = f.loop + 1) {
        if (DAT_006b7588 == f.loop) {
            DAT_006dd4f8 = -0x24;
        }
        else {
            DAT_006dd4f8 = 11;
        }
        f.result = FUN_004417d0((int)DAT_006dc7e0, f.loop) - 1;
        if (0 <= f.result) {
            FUN_00406de0(FUN_004087b0(f.result), f.x, f.loop * 0x14 + 0x28, 0, (int)DAT_006dd4f8);
            LoadStringA(DAT_006f7348, f.loop + 0x134, &DAT_006dace0, 0xff);
            f.cache1 = (int)&DAT_006dace0;
            FUN_00406de0(f.cache1, 0x14, f.loop * 0x14 + 0x28, 0, (int)DAT_006dd4f8);
        }
    }
    LoadStringA(DAT_006f7348, 0x1fdb, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache2, 0x14, 0x6e, 0, 0xdc);
    FUN_00406de0(FUN_004087b0(FUN_004417d0((int)DAT_006dc7e0, DAT_0069c998) - 1), 0x14, 0x7e, 0, 100);
}
