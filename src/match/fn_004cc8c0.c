// MATCH: exact
// Oracle function at virtual address 0x004cc8c0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb8e;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned char * FUN_004087b0(int param_1);
int FUN_00427580(int param_1, int param_2);
unsigned char * FUN_0042aef0(int param_1, int param_2);
unsigned int FUN_0042af30(unsigned int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044d8a0(unsigned int param_1, LPCSTR param_2, LPCSTR param_3, unsigned int param_4);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int rand();
int sprintf();

void FUN_004cc8c0(int param_1, int param_2)
{
    struct {
        int caption_string;
        int format_string;
        int name_string;
        int row;
        int count;
        int values[6];
        unsigned char *record;
        int compound;
        int session;
        int durability;
        int *out;
        char text[200];
        int slot;
    } f;

    for (f.row = param_1; f.row <= param_2; f.row = f.row + 1) {
        f.count = 0;
        f.out = f.values;
        if ((&DAT_0069eb3b)[f.row * 0xe78] != 2) {
            for (f.session = 0; f.session < 3; f.session = f.session + 1) {
                if ((FUN_004417d0(f.row, f.session) == 0) &&
                    (((&DAT_0069eb3b)[f.row * 0xe78] == 0 || (f.session < 2)))) {
                    f.slot = 0;
                    while ((((&DAT_006adb8e)[f.slot * 0xae] != 0 ||
                        ((&DAT_006adb21)[f.slot * 0xae] != 14)) && (f.slot < 0x4e))) {
                        f.slot = f.slot + 1;
                    }
                    if (f.slot >= 0x4e) {
                        f.slot = (int)(char)FUN_00427580(0xffffffff, f.slot);
                    }
                    else {
                        f.record = &DAT_006adb20 + f.slot * 0xae;
                    }
                    f.durability = ((rand() * 2) / 0x7fff) * 0x10 + ((unsigned int)DAT_0069cf0c - (int)DAT_0069eb24);
                    if ((&DAT_0069eb3b)[f.row * 0xe78] == 1) {
                        f.durability = 1;
                    }
                    else {
                        if (FUN_0042af30(f.slot) != 0) {
                            f.compound = (int)FUN_0042aef0(f.row, f.session);
                            if (*(short *)(f.compound + 0x32) > 0) {
                                f.durability = (int)*(short *)(f.compound + 0x32);
                            }
                            else {
                                f.durability = 1;
                            }
                        }
                    }
                    f.record[1] = (unsigned char)f.row;
                    f.record[2] = (unsigned char)f.session;
                    f.record[9] = (unsigned char)f.durability;
                    f.record[8] = f.record[9];
                    if ((&DAT_0069eb3b)[f.row * 0xe78] == 1) {
                        LoadStringA(DAT_006f7348, f.session + 0x134, &DAT_006e8a00, 0xff);
                        f.name_string = (int)&DAT_006e8a00;
                        LoadStringA(DAT_006f7348, 0x23a0, &DAT_006dace0, 0xff);
                        f.format_string = (int)&DAT_006dace0;
                        sprintf(f.text, f.format_string, f.name_string, FUN_004087b0(f.slot));
                        if (DAT_0057b2ee != 0) goto message_done;
                    message_body:
                        LoadStringA(DAT_006f7348, 0x2201, &DAT_006dace0, 0xff);
                        f.caption_string = (int)&DAT_006dace0;
                        FUN_0044d8a0(DAT_006e932c, f.text, f.caption_string, 0);
                    message_done:
                        ;
                        *f.out = f.session;
                        f.out = f.out + 1;
                        *f.out = f.slot;
                        f.out = f.out + 1;
                        f.count = f.count + 1;
                    }
                }
            }
            if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
                if ((f.row >= 0) && (((DAT_0057b2ea + 0) + 0) > f.row)) {
                    FUN_00506c40(0x55, 0, f.row, 0, &f.count, 0x1c);
                }
            }
        outer_bottom:
            ;
        }
    }
}
