// MATCH: exact
// Oracle function at virtual address 0x00451a80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c998;
extern unsigned char DAT_0069cf0c;
extern char DAT_0069def0;
extern char DAT_0069def2;
extern char DAT_0069def4;
extern char DAT_0069defc;
extern char DAT_0069defd;
extern char DAT_0069df01;
extern char DAT_0069e0f0;
extern char DAT_0069e890;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb32;
extern unsigned char DAT_0069eb35[];
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb38[];
extern unsigned char DAT_0069eb3b;
extern char DAT_006b60d0;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
extern char s________0071764c[];
extern char s_compicon_edy_00717654[];
unsigned int FUN_00403460(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004432a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00452350(unsigned int param_1);
char * FUN_00477ad0(char *param_1, char *param_2);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);

void FUN_00451a80(int param_1)
{
    struct {
        int tempy;
        int cache;
        int value;
        int driverloop;
        char bitmap[1024];
        int coord;
        int x;
        int icons;
        char filename[152];
        int count;
    } frame;

    frame.icons = 0;
    DAT_006dd4f8 = 0xb;
    frame.x = 0x7e;
    FUN_004433b0(&DAT_0069e890 + (char)(&DAT_0069def0)[DAT_006e8b04 * 0x20] * 0x14, frame.x, 0x69, 0x46, 0);
    frame.coord = FUN_004037b0((int)*(short *)(&DAT_0069def4 + DAT_006e8b04 * 0x20), frame.x, 0xa5, 0);
    LoadStringA(DAT_006f7348, 0x23af, &DAT_006dace0, 0xff);
    frame.cache = (int)&DAT_006dace0;
    FUN_004039a0(frame.cache, frame.coord + 3, 0xa5, 0);
    FUN_004037b0((int)*(short *)(&DAT_0069def2 + DAT_006e8b04 * 0x20), frame.x, 0x91, 0);
    FUN_004433b0(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14, frame.x, 0x7d, 100, 0
        );
    FUN_004432a0((int)(char)(&DAT_0069defc)[DAT_006e8b04 * 0x20], frame.x, 0xb9, 0x28, 0);
    frame.count = 0;
    for (frame.driverloop = 0; frame.driverloop < 0xd; frame.driverloop = frame.driverloop + 1) {
        if (((unsigned char)DAT_0069eb35[frame.driverloop * 0xe78] == DAT_006e8b04) &&
            ((unsigned char)(&DAT_0069eb3b)[frame.driverloop * 0xe78] != 2)) {
            if (frame.driverloop != ((&DAT_0069c998)[0] + 0)) {
                frame.count = frame.count + 1;
                frame.tempy = frame.icons;
                frame.icons = frame.icons + 1;
                FUN_004433b0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[frame.driverloop * 0xe78] * 0x14, 0x11d,
                    frame.tempy * 0xf + 0x69, 100, 0);
            }
        }
    }
    if (frame.count == 0) {
        FUN_004433b0(s________0071764c, 0x11d, 0x69, 100, 0);
    }
    FUN_004039a0((&PTR_s_xxxxxxxxxx_00716050)[(char)(&DAT_0069df01)[DAT_006e8b04 * 0x20]], 0xfa, 0xb9, 0)
        ;
    frame.coord = 0xaa;
    FUN_00477ad0(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14, frame.filename);
    if (0 <= DAT_0069c998) {
        FUN_00403460(s_compicon_edy_00717654, frame.bitmap, 0x400,
            (&DAT_0069eb32)[DAT_0069c998 * 0xe78]);
        if ((&DAT_0069eb3b)[DAT_0069c998 * 0xe78] != 2) {
            DAT_006dd4f8 = 10;
            DAT_006dd4f8 = 0xe0;
        }
        if (FUN_00452350(DAT_0069eb35[DAT_0069c998 * 0xe78]) != 0) {
            FUN_00477ad0(&DAT_006b60d0 +
                (char)(&DAT_0069defd)[(unsigned int)(unsigned char)DAT_0069eb35[DAT_0069c998 * 0xe78] * 0x20] *
                0x14, frame.filename);
        }
    }
    FUN_0049d850(0x1e, 0x148, 200, 0x3c);
    if ((unsigned char)DAT_0069eb35[DAT_006dc7e0 * 0xe78] == DAT_006e8b04) {
        frame.value = (unsigned int)DAT_0069cf0c - (int)DAT_0069eb24;
        if ((unsigned int)(unsigned char)DAT_0069eb38[DAT_006dc7e0 * 0xe78 - 3] ==
            (unsigned int)(unsigned char)DAT_0069eb38[DAT_006dc7e0 * 0xe78]) {
            if (DAT_0069eb38[DAT_006dc7e0 * 0xe78] != '') {
                frame.value = frame.value + ((unsigned char)(&DAT_0069eb37)[DAT_006dc7e0 * 0xe78] - 1) * 0x10;
            }
        }
        if ((&DAT_0069eb37)[DAT_006dc7e0 * 0xe78] == 0) {
            FUN_004f05b0(0xffffffff,
                &DAT_006b60d0 + (unsigned int)(unsigned char)DAT_0069eb35[DAT_006dc7e0 * 0xe78] * 0x14,
                frame.value);
        }
        else {
            FUN_004f05b0(0, &DAT_006b60d0 + (unsigned int)(unsigned char)DAT_0069eb35[DAT_006dc7e0 * 0xe78] * 0x14,
                frame.value);
        }
        FUN_0044d6a0(0x1e, 0x148, 200, 0x3c);
    }
    if (param_1 != 0) {
        FUN_0044d6a0(0x9b, 0x50, 0xfa, 300);
    }
}
