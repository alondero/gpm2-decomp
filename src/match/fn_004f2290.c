// MATCH: exact
// Oracle function at virtual address 0x004f2290.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_00692f9c;
extern unsigned char DAT_0069c874;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069eb52;
extern unsigned char DAT_0069eb54;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern signed char DAT_006dd4f8;
extern unsigned char DAT_006dfa30;
extern unsigned char DAT_006dfa4e;
extern unsigned char DAT_006dfa50;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071b2d8;
extern unsigned char DAT_0071b2dc;
extern unsigned char DAT_0071b2e0;
extern unsigned char *PTR_DAT_0071ce00;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);
int sprintf();

void FUN_004f2290(void)
{
    struct frame {
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int count_index;
        unsigned int value;
        int row;
        int loop;
        int width;
        char text[152];
        int count;
    } f;

    f.value = 0;
    FUN_0040bd30(0x1a);
    FUN_00429f90();
    LoadStringA(DAT_006f7348, 0x3af6, &DAT_006dace0, 0xff);
    f.slot0 = &DAT_006dace0;
    f.width = FUN_00406de0(f.slot0, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(DAT_006f7348, 0x223f, &DAT_006dace0, 0xff);
    f.slot1 = &DAT_006dace0;
    FUN_00406de0(f.slot1, f.width, 0x35, 6, 0xb);
    f.row = 0x43;
    LoadStringA(DAT_006f7348, 0x891, &DAT_006dace0, 0xff);
    f.slot2 = &DAT_006dace0;
    FUN_00406de0(f.slot2, 0xc6, f.row, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x892, &DAT_006dace0, 0xff);
    f.slot3 = &DAT_006dace0;
    sprintf(f.text, f.slot3, (unsigned int)DAT_0069c874);
    FUN_00406de0(f.text, 0x11e, f.row, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x2240, &DAT_006dace0, 0xff);
    f.slot4 = &DAT_006dace0;
    FUN_00406de0(f.slot4, 0x15f, f.row, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x2241, &DAT_006dace0, 0xff);
    f.slot5 = &DAT_006dace0;
    FUN_00406de0(f.slot5, 0x15f, f.row + 0xc, 0, 0xdc);
    f.row = f.row + 0x18;
    for (f.loop = 0; f.loop < 5; f.loop = f.loop + 1) {
        f.value = *(unsigned int *)(&DAT_00692f9c + (f.loop + 2) * 0x40);
        if ((unsigned char)(&DAT_0069eb50)[DAT_0069c994 * 0xe78] == f.value) {
            DAT_006dd4f8 = 'd';
        }
        else {
            DAT_006dd4f8 = 11;
        }
        FUN_00406de0((&PTR_DAT_0071ce00)[*(short *)(&DAT_006dfa4e + f.value * 0x24)], 0xc6, f.row, 0,
            DAT_006dd4f8);
        if ((unsigned char)(&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] == f.value) {
            sprintf(f.text, &DAT_0071b2d8, *(unsigned int *)(&DAT_0069eb54 + DAT_006dc7e0 * 0xe78));
        }
        else {
            sprintf(f.text, &DAT_0071b2dc, *(unsigned int *)(&DAT_006dfa50 + f.value * 0x24));
        }
        FUN_00406de0(f.text, 0x11e, f.row, 0, (int)DAT_006dd4f8);
        f.count = 0;
        for (f.count_index = 0; f.count_index < 0xd; f.count_index = f.count_index + 1) {
            if (((&DAT_0069eb3b)[f.count_index * 0xe78] != 2) &&
                ((unsigned char)(&DAT_0069eb50)[f.count_index * 0xe78] == f.value)) {
                f.count = f.count + 1;
            }
        }
        sprintf(f.text, &DAT_0071b2e0, f.count);
        FUN_00406de0(f.text, 0x16a, f.row, 0, (int)DAT_006dd4f8);
        f.row = f.row + 0x26;
    }
    if ((&DAT_0069eb50)[DAT_0069c994 * 0xe78] == 5) {
        DAT_006dd4f8 = 'd';
    }
    else {
        DAT_006dd4f8 = 11;
    }
    LoadStringA(DAT_006f7348, 900, &DAT_006dace0, 0xff);
    f.slot6 = &DAT_006dace0;
    FUN_00406de0(f.slot6, 0xc6, f.row, 0, (int)DAT_006dd4f8);
    LoadStringA(DAT_006f7348, 900, &DAT_006dace0, 0xff);
    f.slot7 = &DAT_006dace0;
    FUN_00406de0(f.slot7, 0x11e, f.row, 0, (int)DAT_006dd4f8);
    f.count = 0;
    for (f.count_index = 0; f.count_index < 0xd; f.count_index = f.count_index + 1) {
        if ((&DAT_0069eb50)[f.count_index * 0xe78] == 5) {
            f.count = f.count + 1;
        }
    }
    FUN_004037b0(f.count, 0x16a, f.row, (int)DAT_006dd4f8);
    if ((&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] != '') {
        FUN_004f05b0((&DAT_0069eb50)[DAT_006dc7e0 * 0xe78],
            &DAT_006dfa30 + (unsigned int)(unsigned char)(&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] * 0x24,
            (&DAT_0069eb52)[DAT_006dc7e0 * 0xe78]);
    }
    else {
        FUN_004f05b0(0xffffffff, 0, 0);
    }
}
