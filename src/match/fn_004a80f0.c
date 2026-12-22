// MATCH: exact
// Oracle function at virtual address 0x004a80f0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

extern unsigned int DAT_00638ba8;
extern char DAT_00647460;
extern unsigned char DAT_006b4780;
int FUN_005115b0(int param_1, int param_2, int param_3);
int rand();

void FUN_004a80f0(void)
{
#pragma pack(push, 1)
    struct {
        int flag;
        int counter;
        int random;
        char *row;
    } f;
#pragma pack(pop)

    for (f.counter = 0; f.counter < 0x27; f.counter = f.counter + 1) {
        if ((*(unsigned char *)(f.counter * 0x606 + 0x514 + DAT_00638ba8) == 5) ||
            (*(unsigned char *)(f.counter * 0x606 + 0x514 + DAT_00638ba8) == 0x19)) {
            f.flag = 1;
        }
        else {
            f.flag = 0;
        }
        if ((f.flag) && ((&DAT_00647460)[f.counter] != 0)) {
            f.row = (char *)&DAT_006b4780 +
                (unsigned int)*(unsigned char *)(f.counter * 0x606 + 0x26 + DAT_00638ba8) * 0x90 * 1 +
                *(short *)(f.counter * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0;
            switch((&DAT_00647460)[f.counter]) {
            case 4:
                do {
                    f.random = (rand() * 0x13) / 0x7fff;
                } while (FUN_005115b0((int)*(short *)(f.counter * 0x606 + 0x24 + DAT_00638ba8),
                    *(unsigned char *)(f.counter * 0x606 + 0x26 + DAT_00638ba8), f.random) == 0);
                *(short *)(f.row + f.random * 2 + 0x2e) = 0;
                break;
            case 5:
                *(short *)(f.row + 0x34) = 0;
                break;
            case 7:
                *(short *)(f.row + 0x2e) = 0;
                break;
            case 8:
                *(short *)(f.row + 0x3c) = 0;
                break;
            case 9:
                *(short *)(f.row + 0x32) = 0;
                break;
            case 0xf:
                *(short *)(f.row + 0x36) = 0;
                break;
            }
        }
    }
}
