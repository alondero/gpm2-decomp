// MATCH: exact
// Oracle function at virtual address 0x0045f220.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern short DAT_00645d02;
extern int DAT_0069c998;
extern char DAT_006dace0;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_0045f640(void);
int FUN_0045f690(void);
int strcat();
int strcpy();

void FUN_0045f220(void)
{
    struct {
        char *slot12;
        char *slot11;
        char *slot10;
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int unused;
        int mode;
        char local_a0[52];
        char local_6c[52];
        char local_38[52];
    } frame;

    frame.unused = 0;
    frame.mode = DAT_0069c998;
    LoadStringA(DAT_006f7348, 0x1af4, &DAT_006dace0, 0xff);
    frame.slot0 = &DAT_006dace0;
    strcpy(frame.local_38, frame.slot0);
    LoadStringA(DAT_006f7348, 0x1af4, &DAT_006dace0, 0xff);
    frame.slot1 = &DAT_006dace0;
    strcpy(frame.local_6c, frame.slot1);
    LoadStringA(DAT_006f7348, 0x1af4, &DAT_006dace0, 0xff);
    frame.slot2 = &DAT_006dace0;
    strcpy(frame.local_a0, frame.slot2);
    if (DAT_00645d02 == 6) {
        frame.mode = 2;
    }
    switch (frame.mode) {
    case 0:
        LoadStringA(DAT_006f7348, 0x1af5, &DAT_006dace0, 0xff);
        frame.slot3 = &DAT_006dace0;
        strcat(frame.local_38, frame.slot3);
        LoadStringA(DAT_006f7348, 0x1af6, &DAT_006dace0, 0xff);
        frame.slot4 = &DAT_006dace0;
        strcat(frame.local_6c, frame.slot4);
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x1af7, &DAT_006dace0, 0xff);
        frame.slot5 = &DAT_006dace0;
        strcat(frame.local_38, frame.slot5);
        LoadStringA(DAT_006f7348, 0x1af6, &DAT_006dace0, 0xff);
        frame.slot6 = &DAT_006dace0;
        strcat(frame.local_6c, frame.slot6);
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x1af7, &DAT_006dace0, 0xff);
        frame.slot7 = &DAT_006dace0;
        strcat(frame.local_38, frame.slot7);
        LoadStringA(DAT_006f7348, 0x1af5, &DAT_006dace0, 0xff);
        frame.slot8 = &DAT_006dace0;
        strcat(frame.local_6c, frame.slot8);
        LoadStringA(DAT_006f7348, 0x1af6, &DAT_006dace0, 0xff);
        frame.slot9 = &DAT_006dace0;
        strcat(frame.local_a0, frame.slot9);
        break;
    }
    LoadStringA(DAT_006f7348, 0x1af8, &DAT_006dace0, 0xff);
    frame.slot10 = &DAT_006dace0;
    FUN_00405b30(frame.slot10, 0xe1, 0x100, 0, FUN_0045f640, FUN_0045f690);
    LoadStringA(DAT_006f7348, 0x11de, &DAT_006dace0, 0xff);
    frame.slot11 = &DAT_006dace0;
    FUN_00405f00(0, frame.slot11, 0, 0, 2, 99, 1, 0, 0x4100);
    LoadStringA(DAT_006f7348, 0x1af9, &DAT_006dace0, 0xff);
    frame.slot12 = &DAT_006dace0;
    FUN_00405f00(0, frame.slot12, 0, 0x28, 5, 0x31, 0, 0, 0x200);
    FUN_00405f00(0, frame.local_38, 0, 0x50, 5, 0x32, 0, 0, 0x200);
    FUN_00405f00(0, frame.local_6c, 0, 0x78, 5, 0x33, 0, 0, 0x200);
    if (DAT_00645d02 == 6) {
        FUN_00405f00(0, frame.local_a0, 0, 0xa0, 5, 0x34, 0, 0, 0x200);
    }
    FUN_00406770(0);
}
