// MATCH: exact
// Oracle function at virtual address 0x004eb040.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_005b0ae0;
extern unsigned char DAT_005b0af0;
extern int DAT_005b0b04;
extern unsigned char DAT_00645dda;
extern short DAT_0066dc40;
extern short DAT_0066dc42;
extern short DAT_0069cebc;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00717610;
extern unsigned int DAT_0071be7c;
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00411bf0(unsigned char *param_1);
int FUN_00412760(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
char * FUN_00520450(char *param_1);
int strcpy();

void FUN_004eb040(void)
{
    struct frame {
        int footer2;
        int footer1;
        int index;
        char *name;
        int width;
        int record;
        int counter;
        int y;
        char text[52];
        int participant;
    } f;

    f.y = DAT_005b0b04;
    f.index = (int)(unsigned char)DAT_005b0ae0;
    DAT_0071be7c++;
    if ((int)DAT_0071be7c < 3) {
        goto function_done;
    counter_dead_jump:
        goto counter_reset_done;
    }
    DAT_0071be7c = 0;
counter_reset_done:
    FUN_00412760();
    if (0x1a < DAT_00645dda) {
        DAT_00645dda = 0x1a;
    }
    DAT_00645dda = (DAT_0069cebc * 1) < (int)(unsigned int)DAT_00645dda ? (DAT_0069cebc * 1) : (int)(unsigned int)DAT_00645dda;
    if ((int)(unsigned char)DAT_00645dda == f.index) {
        DAT_005b0ae0 = 0;
        f.index = (int)(unsigned char)DAT_005b0ae0;
    }
    f.y = 0x46;
    for (f.counter = 0; f.counter < 8; f.counter = f.counter + 1) {
        if ((int)(unsigned char)DAT_00645dda > f.index) {
            f.participant = (int)(&DAT_0066dc40)[f.index * 7];
            f.record = (int)(&DAT_0066dc42)[f.index * 7];
            if ((&DAT_0066dc42)[f.index * 7] != -1) {
                f.participant = (int)(&DAT_0066dc40)[f.index * 7];
                f.record = (int)(&DAT_0066dc42)[f.index * 7];
                f.name = FUN_00520450(FUN_004087b0(f.participant));
                FUN_004091c0(f.index, 0x32, f.y - 3, 0x21, 0x21, DAT_00713cf0);
                FUN_004091c0((&DAT_0069eb33)[f.record * 0xe78], 0x136, f.y, 0x80, 0x1e, DAT_006f7344);
                f.y = f.y + 3;
                if ((&DAT_0069eb3b)[f.record * 0xe78] == '') {
                    FUN_0040d810(f.name, 0x82, f.y, 0xe0, 0, 0);
                }
                else {
                    FUN_0040d810(f.name, 0x82, f.y, 0xdc, 0, 0);
                }
                FUN_0040d810(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.record * 0xe78] * 0x14, 0x1cc, f.y,
                    0xe0, 0, 0);
                f.y = f.y + 0x20;
                f.index = f.index + 1;
                DAT_005b0ae0++;
            }
            else {
                DAT_005b0ae0 = 0;
            }
        }
        else {
            DAT_005b0ae0 = 0;
        }
    }
    if ((FUN_0044fce0() == 1) && (DAT_00717610 == 1)) {
        FUN_0044eb90(1, 0x40);
    }
    else {
        FUN_0044eb90(1, 0);
    }
    strcpy(f.text, &DAT_005b0af0);
    FUN_00411bf0(f.text);
    LoadStringA(DAT_006f7348, 0x7d2, &DAT_006dace0, 0xff);
    f.footer1 = (int)&DAT_006dace0;
    f.width = FUN_0040d810(f.footer1, 0x15, 0x1b, 10, 0, 0);
    FUN_0040d810(f.text, f.width, 0x1b, 10, 0, 0);
    LoadStringA(DAT_006f7348, 0x7d2, &DAT_006dace0, 0xff);
    f.footer2 = (int)&DAT_006dace0;
    f.width = FUN_0040d810(f.footer2, 0x13, 0x19, 0xdc, 0, 0);
    FUN_0040d810(f.text, f.width, 0x19, 0xe0, 0, 0);
    FUN_0044d6a0(0, 0, 0x280, 0x1e0);
function_done:
    ;
}
