// MATCH: exact
// Oracle function at virtual address 0x00417c60.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_0069c994;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb50;
extern unsigned char DAT_006adb89;
extern unsigned char DAT_006adb8a;
extern char DAT_006adb8b;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned char DAT_00715d54;
extern unsigned char DAT_00715d58;
extern unsigned char DAT_00715d5c;
extern unsigned char *PTR_s_Brazil_0071e800;
extern char s__d__d_00715d4c[];
int FUN_004037b0(int a1, int a2, int a3, int a4);
int FUN_004039a0();
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00414540(int param_1);
int FUN_00417310(int param_1, int param_2);
int FUN_00417370(int param_1);
int FUN_004174c0(int param_1);
int FUN_00429f90(void);
unsigned int FUN_0042ace0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
unsigned int FUN_0042b2c0(unsigned int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0049d850(int p1, int row, int width, int height);
int FUN_004a61e0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();
int strcpy();

void FUN_00417c60(void)
{
    struct {
        char *slot29;
        char *slot28;
        char *slot27;
        char *slot26;
        char *slot25;
        char *slot24;
        char *slot23;
        char *slot22;
        char *slot21;
        char *slot20;
        char *slot19;
        char *slot18;
        char *slot17;
        char *slot16;
        char *slot15;
        char *slot14;
        char *slot13;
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
        int local_9c;
        int dead_c994;
        unsigned int uVar6;
        int iVar1;
        int iVar5;
        int iVar3;
        int local_84;
        int x24;
        int iVar4;
        int iVar2;
        char local_74[80];
        int local_24;
        char local_20[20];
        int local_c;
        unsigned int local_8;
    } frame;

    frame.dead_c994 = DAT_0069c994;
    frame.uVar6 = FUN_004417d0((int)(short)DAT_006dc7e0, DAT_0069c99c) - 1;
    frame.local_84 = 0x153;
    frame.x24 = 0x24;
    frame.local_8 = 0x1d0;
    if ((unsigned char)(&DAT_006adb21)[DAT_0069c994 * 0xae] == DAT_006dc7e0) {
        FUN_0040bd30(9);
        frame.local_84 = 0x24;
    }
    else {
        FUN_0040bd30(8);
    }
    LoadStringA(DAT_006f7348, 0x26aa, &DAT_006dace0, 0xff);
    frame.slot0 = &DAT_006dace0;
    FUN_00406de0(frame.slot0, frame.local_8, 0xf4, 0, 0xb);
    if ((&DAT_006adb50)[DAT_0069c994 * 0xae] != 0) {
        LoadStringA(DAT_006f7348, 0x276b, &DAT_006dace0, 0xff);
        frame.slot1 = &DAT_006dace0;
        FUN_00406de0(frame.slot1, frame.local_8, 0x105, 0, 0xc1);
    }
    else {
        LoadStringA(DAT_006f7348, 0x26a9, &DAT_006dace0, 0xff);
        frame.slot2 = &DAT_006dace0;
        FUN_00406de0(frame.slot2, frame.local_8, 0x105, 0, 0xc1);
    }
    LoadStringA(DAT_006f7348, 0x26a5, &DAT_006dace0, 0xff);
    frame.slot3 = &DAT_006dace0;
    FUN_00406de0(frame.slot3, frame.local_8, 0x11f, 0, 0xc1);
    if ((&DAT_006adb50)[DAT_0069c994 * 0xae] == 0) {
        LoadStringA(DAT_006f7348, 0x2691, &DAT_006dace0, 0xff);
        frame.slot4 = &DAT_006dace0;
        frame.local_c = FUN_00406de0(frame.slot4, frame.local_8, 0x138, 0, 0xc1);
        LoadStringA(DAT_006f7348, 0x26a7, &DAT_006dace0, 0xff);
        frame.slot5 = &DAT_006dace0;
        FUN_00406de0(frame.slot5, frame.local_c + 2, 0x138, 0, 100);
        LoadStringA(DAT_006f7348, 0x26a8, &DAT_006dace0, 0xff);
        frame.slot6 = &DAT_006dace0;
        FUN_00406de0(frame.slot6, frame.local_8, 0x14e, 0, 100);
    }
    FUN_00429f90();
    FUN_00417370(4);
    FUN_004174c0(4);
    LoadStringA(DAT_006f7348, 0x268a, &DAT_006dace0, 0xff);
    frame.slot7 = &DAT_006dace0;
    FUN_00406de0(frame.slot7, frame.local_84, 0x3c, 4, 0xb);
    LoadStringA(DAT_006f7348, 0x26a3, &DAT_006dace0, 0xff);
    frame.slot8 = &DAT_006dace0;
    frame.local_9c = FUN_00406de0(frame.slot8, frame.local_84, 100, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268c, &DAT_006dace0, 0xff);
    frame.slot9 = &DAT_006dace0;
    frame.local_c = FUN_00406de0(frame.slot9, frame.local_84, 0x73, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268d, &DAT_006dace0, 0xff);
    frame.slot10 = &DAT_006dace0;
    frame.local_24 = FUN_00406de0(frame.slot10, frame.local_84, 0x82, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x26a4, &DAT_006dace0, 0xff);
    frame.slot11 = &DAT_006dace0;
    frame.iVar1 = FUN_00406de0(frame.slot11, frame.local_84 + 0x48, 0x82, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268f, &DAT_006dace0, 0xff);
    frame.slot12 = &DAT_006dace0;
    frame.iVar2 = FUN_00406de0(frame.slot12, frame.local_84, 0xa1, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x26a5, &DAT_006dace0, 0xff);
    frame.slot13 = &DAT_006dace0;
    frame.iVar3 = FUN_00406de0(frame.slot13, frame.local_84 + 0x7e, 0xa1, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x2679, &DAT_006dace0, 0xff);
    frame.slot14 = &DAT_006dace0;
    frame.iVar4 = FUN_00406de0(frame.slot14, frame.local_84, 0x91, 0, 0xc1);
    if ((&DAT_006adb50)[DAT_0069c994 * 0xae] == 0) {
        LoadStringA(DAT_006f7348, 0x2691, &DAT_006dace0, 0xff);
        frame.slot15 = &DAT_006dace0;
        frame.iVar5 = FUN_00406de0(frame.slot15, frame.local_84, 0xb4, 0, 0xc1);
        LoadStringA(DAT_006f7348, 0x2692, &DAT_006dace0, 0xff);
        frame.slot16 = &DAT_006dace0;
        FUN_00406de0(frame.slot16, frame.iVar5 + 5, 0xb4, 0, 100);
        LoadStringA(DAT_006f7348, 0x2693, &DAT_006dace0, 0xff);
        frame.slot17 = &DAT_006dace0;
        frame.iVar5 = FUN_00406de0(frame.slot17, frame.iVar5 + 5, 0xc4, 0, 100);
    }
    else {
        FUN_0049d850(0x216, 0x134, 0x4f, 0x2a);
    }
    DAT_006dd4f8 = 0xb;
    FUN_004037b0((&DAT_006adb2a)[DAT_0069c994 * 0xae], frame.local_24 + 5, 0x82, 0);
    FUN_004039a0(FUN_004087b0(DAT_0069c994), frame.local_c + 5, 0x73, 0);
    FUN_004039a0((&PTR_s_Brazil_0071e800)[(unsigned char)(&DAT_006adb89)[DAT_0069c994 * 0xae]], frame.iVar4 + 5, 0x91, 0
        );
    if ((unsigned char)(&DAT_006adb21)[DAT_0069c994 * 0xae] == DAT_006dc7e0) {
        LoadStringA(DAT_006f7348, 0x1920, &DAT_006dace0, 0xff);
        frame.slot18 = &DAT_006dace0;
        FUN_004039a0(frame.slot18, frame.x24, 0x51, 6);
    }
    else {
        LoadStringA(DAT_006f7348, 0x1920, &DAT_006dace0, 0xff);
        frame.slot19 = &DAT_006dace0;
        FUN_004039a0(frame.slot19, frame.x24, 0x51, 6);
        LoadStringA(DAT_006f7348, 0x1921, &DAT_006dace0, 0xff);
        frame.slot20 = &DAT_006dace0;
        FUN_004039a0(frame.slot20, frame.local_84, 0x51, 6);
    }
    FUN_00414540(DAT_0069c994);
    FUN_004091c0(0, frame.local_84 + 0xc9, 0x38, 0x40, 0x40, DAT_00713cf0);
    FUN_0042ace0(DAT_0069c994, frame.iVar2 + 5, 0xa1, 1);
    sprintf(frame.local_74, s__d__d_00715d4c, (unsigned int)(unsigned char)(&DAT_006adb29)[DAT_0069c994 * 0xae],
        (unsigned int)(unsigned char)(&DAT_006adb28)[DAT_0069c994 * 0xae]);
    FUN_004039a0(frame.local_74, frame.iVar3 + 5, 0xa1, 0);
    if ((&DAT_006adb50)[DAT_0069c994 * 0xae] == 0) {
        FUN_004a61e0(&DAT_00715d54, *(unsigned int *)(&DAT_006adb38 + DAT_0069c994 * 0xae), frame.iVar5 + 5,
            0xb4, 0);
        FUN_004a61e0(&DAT_00715d58, *(unsigned int *)(&DAT_006adb3c + DAT_0069c994 * 0xae), frame.iVar5 + 5,
            0xc4, 0);
    }
    if (FUN_0042b2c0(DAT_0069c994) != 0) {
        if ((unsigned char)(&DAT_006adb2a)[DAT_0069c994 * 0xae] >= 0x15) {
            FUN_004039a0(&DAT_0069e0f0 + 0x104, frame.iVar1 + 5, 0x82, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x2737, &DAT_006dace0, 0xff);
            frame.slot21 = &DAT_006dace0;
            FUN_004039a0(frame.slot21, frame.iVar1 + 5, 0x82, 0);
        }
    }
    else {
        FUN_004039a0(&DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)
            [(unsigned int)(unsigned char)(&DAT_006adb21)[DAT_0069c994 * 0xae] * 0xe78] * 0x14,
            frame.iVar1 + 5, 0x82, 0);
    }
    switch (DAT_0069c99c) {
    case 0:
        LoadStringA(DAT_006f7348, 0x13e, &DAT_006dace0, 0xff);
        frame.slot22 = &DAT_006dace0;
        strcpy(frame.local_20, frame.slot22);
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x13f, &DAT_006dace0, 0xff);
        frame.slot23 = &DAT_006dace0;
        strcpy(frame.local_20, frame.slot23);
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x136, &DAT_006dace0, 0xff);
        frame.slot24 = &DAT_006dace0;
        strcpy(frame.local_20, frame.slot24);
        break;
    }
    if ((unsigned char)(&DAT_006adb21)[DAT_0069c994 * 0xae] != DAT_006dc7e0) {
        frame.local_9c = FUN_004039a0(frame.local_20, frame.local_9c + 4, 100, 0) + 4;
    }
    if ((&DAT_006adb8b)[DAT_0069c994 * 0xae] != 0) {
        frame.local_9c = FUN_004039a0(&DAT_00715d5c, frame.local_9c, 100, 0) + 4;
        if ((&DAT_006adb8a)[DAT_0069c994 * 0xae] == 0) {
            LoadStringA(DAT_006f7348, 0x23b3, &DAT_006dace0, 0xff);
            frame.slot25 = &DAT_006dace0;
            FUN_004039a0(frame.slot25, frame.local_9c, 100, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x235e, &DAT_006dace0, 0xff);
            frame.slot26 = &DAT_006dace0;
            FUN_004039a0(frame.slot26, frame.local_9c, 100, 0);
        }
    }
    if (FUN_00417310((int)(short)DAT_006dc7e0, DAT_0069c994) != 0) {
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x1969, &DAT_006dace0, 0xff);
        frame.slot27 = &DAT_006dace0;
        frame.local_c = FUN_004039a0(frame.slot27, 0x1e, 0xf4, 0);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(FUN_004087b0(DAT_0069c994), frame.local_c + 4, 0xf4, 0);
    }
    else {
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x143, &DAT_006dace0, 0xff);
        frame.slot28 = &DAT_006dace0;
        FUN_004039a0(frame.slot28, 0x41, 0xf4, 0);
        LoadStringA(DAT_006f7348, 0x144, &DAT_006dace0, 0xff);
        frame.slot29 = &DAT_006dace0;
        FUN_004039a0(frame.slot29, 0x41, 0x103, 0);
    }
}
