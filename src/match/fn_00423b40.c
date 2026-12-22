// MATCH: exact
// Oracle function at virtual address 0x00423b40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d254;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069f2b5;
extern unsigned char DAT_0069f2d6;
extern unsigned char DAT_0069f2f7;
extern unsigned char DAT_0069f318;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d56;
int FUN_004244a0(unsigned int param_1, int param_2);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

void FUN_00423b40(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5,
    unsigned int param_6, unsigned int param_7)
{
    struct {
        int local_18;
        int cached;
        int uVar1;
        int iVar3;
        unsigned int uVar2;
    } frame;

    frame.iVar3 = FUN_00441650(param_3);
    frame.cached = (char)(&DAT_006b3d31)[param_2 * 0x4c];
    switch(param_1) {
    case 4:
        (&DAT_006b3d32)[frame.iVar3 * 0x4c] = (&DAT_006b3d31)[frame.iVar3 * 0x4c];
        (&DAT_006b3d32)[param_2 * 0x4c] = (&DAT_006b3d31)[param_2 * 0x4c];
        *(unsigned int *)(&DAT_006b3d38 + frame.iVar3 * 0x4c) = 1;
        (&DAT_006b3d31)[frame.iVar3 * 0x4c] = (&DAT_006b3d31)[param_2 * 0x4c];
        (&DAT_006b3d31)[param_2 * 0x4c] = (unsigned char)param_3;
        *(unsigned int *)(&DAT_006b3d34 + param_2 * 0x4c) = param_4;
        *(unsigned int *)(&DAT_006b3d38 + param_2 * 0x4c) = param_5;
        (&DAT_006b3d3c)[param_2 * 0x4c] = (unsigned char)param_5;
        *(unsigned int *)(&DAT_006b3d44 + param_2 * 0x4c) = param_6;
        *(unsigned int *)(&DAT_006b3d48 + param_2 * 0x4c) = param_7;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
            frame.uVar2 = *(unsigned int *)(&DAT_006b3d56 + frame.iVar3 * 0x4c + frame.local_18 * 4);
            *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
                *(short *)(&DAT_006b3d4c + frame.local_18 * 2 + param_2 * 0x4c);
            *(unsigned int *)(&DAT_006b3d56 + frame.iVar3 * 0x4c + frame.local_18 * 4) =
                *(unsigned int *)(&DAT_006b3d56 + frame.local_18 * 4 + param_2 * 0x4c);
            *(short *)(&DAT_006b3d4c + frame.local_18 * 2 + param_2 * 0x4c) = frame.uVar1;
            *(unsigned int *)(&DAT_006b3d56 + frame.local_18 * 4 + param_2 * 0x4c) = frame.uVar2;
        }
        (&DAT_0069f2b5)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    case 5:
        frame.iVar3 = FUN_004416b0(param_3);
        frame.cached = (char)(&DAT_006ac4e1)[param_2 * 0x4c];
        (&DAT_006ac4e2)[frame.iVar3 * 0x4c] = (&DAT_006ac4e1)[frame.iVar3 * 0x4c];
        (&DAT_006ac4e2)[param_2 * 0x4c] = (&DAT_006ac4e1)[param_2 * 0x4c];
        *(unsigned int *)(&DAT_006ac4e8 + frame.iVar3 * 0x4c) = 1;
        (&DAT_006ac4e1)[frame.iVar3 * 0x4c] = (&DAT_006ac4e1)[param_2 * 0x4c];
        (&DAT_006ac4e1)[param_2 * 0x4c] = (unsigned char)param_3;
        *(unsigned int *)(&DAT_006ac4e4 + param_2 * 0x4c) = param_4;
        *(unsigned int *)(&DAT_006ac4e8 + param_2 * 0x4c) = param_5;
        *(unsigned int *)(&DAT_006ac4f4 + param_2 * 0x4c) = param_6;
        *(unsigned int *)(&DAT_006ac4f8 + param_2 * 0x4c) = param_7;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
            frame.uVar2 = *(unsigned int *)(&DAT_006ac506 + frame.iVar3 * 0x4c + frame.local_18 * 4);
            *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
                *(short *)(&DAT_006ac4fc + frame.local_18 * 2 + param_2 * 0x4c);
            *(unsigned int *)(&DAT_006ac506 + frame.iVar3 * 0x4c + frame.local_18 * 4) =
                *(unsigned int *)(&DAT_006ac506 + frame.local_18 * 4 + param_2 * 0x4c);
            *(short *)(&DAT_006ac4fc + frame.local_18 * 2 + param_2 * 0x4c) = frame.uVar1;
            *(unsigned int *)(&DAT_006ac506 + frame.local_18 * 4 + param_2 * 0x4c) = frame.uVar2;
        }
        (&DAT_0069f2f7)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    case 6:
        frame.iVar3 = FUN_00441710(param_3);
        frame.cached = (char)(&DAT_006ad151)[param_2 * 0x4c];
        (&DAT_006ad152)[frame.iVar3 * 0x4c] = (&DAT_006ad151)[frame.iVar3 * 0x4c];
        (&DAT_006ad152)[param_2 * 0x4c] = (&DAT_006ad151)[param_2 * 0x4c];
        *(unsigned int *)(&DAT_006ad158 + frame.iVar3 * 0x4c) = 1;
        (&DAT_006ad151)[frame.iVar3 * 0x4c] = (&DAT_006ad151)[param_2 * 0x4c];
        (&DAT_006ad151)[param_2 * 0x4c] = (unsigned char)param_3;
        *(unsigned int *)(&DAT_006ad154 + param_2 * 0x4c) = param_4;
        *(unsigned int *)(&DAT_006ad158 + param_2 * 0x4c) = param_5;
        *(unsigned int *)(&DAT_006ad164 + param_2 * 0x4c) = param_6;
        *(unsigned int *)(&DAT_006ad168 + param_2 * 0x4c) = param_7;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
            frame.uVar2 = *(unsigned int *)(&DAT_006ad176 + frame.iVar3 * 0x4c + frame.local_18 * 4);
            *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
                *(short *)(&DAT_006ad16c + frame.local_18 * 2 + param_2 * 0x4c);
            *(unsigned int *)(&DAT_006ad176 + frame.iVar3 * 0x4c + frame.local_18 * 4) =
                *(unsigned int *)(&DAT_006ad176 + frame.local_18 * 4 + param_2 * 0x4c);
            *(short *)(&DAT_006ad16c + frame.local_18 * 2 + param_2 * 0x4c) = frame.uVar1;
            *(unsigned int *)(&DAT_006ad176 + frame.local_18 * 4 + param_2 * 0x4c) = frame.uVar2;
        }
        (&DAT_0069f2d6)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    case 7:
        frame.iVar3 = FUN_00441770(param_3);
        frame.cached = (char)(&DAT_0069d241)[param_2 * 0x4e];
        (&DAT_0069d242)[frame.iVar3 * 0x4e] = (&DAT_0069d241)[frame.iVar3 * 0x4e];
        (&DAT_0069d242)[param_2 * 0x4e] = (&DAT_0069d241)[param_2 * 0x4e];
        *(unsigned int *)(&DAT_0069d248 + frame.iVar3 * 0x4e) = 1;
        (&DAT_0069d241)[frame.iVar3 * 0x4e] = (&DAT_0069d241)[param_2 * 0x4e];
        (&DAT_0069d241)[param_2 * 0x4e] = (unsigned char)param_3;
        *(unsigned int *)(&DAT_0069d244 + param_2 * 0x4e) = param_4;
        *(unsigned int *)(&DAT_0069d248 + param_2 * 0x4e) = param_5;
        (&DAT_0069d254)[param_2 * 0x4e] = (unsigned char)param_6;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = *(short *)(&DAT_0069d25e + frame.local_18 * 2 + frame.iVar3 * 0x4e);
            frame.uVar2 = *(unsigned int *)(&DAT_0069d268 + frame.local_18 * 4 + frame.iVar3 * 0x4e);
            *(short *)(&DAT_0069d25e + frame.local_18 * 2 + frame.iVar3 * 0x4e) =
                *(short *)(&DAT_0069d25e + frame.local_18 * 2 + param_2 * 0x4e);
            *(unsigned int *)(&DAT_0069d268 + frame.local_18 * 4 + frame.iVar3 * 0x4e) =
                *(unsigned int *)(&DAT_0069d268 + frame.local_18 * 4 + param_2 * 0x4e);
            *(short *)(&DAT_0069d25e + frame.local_18 * 2 + param_2 * 0x4e) = frame.uVar1;
            *(unsigned int *)(&DAT_0069d268 + frame.local_18 * 4 + param_2 * 0x4e) = frame.uVar2;
        }
        (&DAT_0069f318)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    }
    (&DAT_0069eee4)[(param_1 - 4) * 0x34 + param_3 * 0xe78] = 0x21;
}
