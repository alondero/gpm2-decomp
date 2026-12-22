// MATCH: exact
// Oracle function at virtual address 0x00489aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned char DAT_006515a0;
extern unsigned char DAT_006515fa;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0067d82c;
extern unsigned char DAT_0069eb3b;
int FUN_004823f0(unsigned int param_1, int param_2);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_004a1f20(int param_1, int param_2);
int FUN_0051f4e0(int param_1, int param_2);
int FUN_00532960(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00489aa0(unsigned int param_1, int param_2)
{
    struct {
        int result;
        int dead14;
        int dead10;
        int saved;
        int dead8;
        int dead4;
    } frame;

    frame.dead4 = 0;
    frame.dead14 = 0;
    frame.dead8 = 0;
    frame.dead10 = 0;
    frame.saved = (int)DAT_00645d00;
    DAT_00645d00 = 0xffff;
    frame.result = FUN_004a1f20(param_1, param_2);
    DAT_00645d00 = frame.saved;
    if (frame.result == -1) {
        param_1 = 2;
        DAT_00645d00 = 0xffff;
        frame.result = FUN_004a1f20(param_1, param_2);
        DAT_00645d00 = frame.saved;
        if (frame.result == -1) return;
    }
    FUN_0051f4e0(frame.result, (int)*(short *)(frame.result * 0x606 + 0x24 + DAT_00638ba8));
    DAT_0067d82c++;

    (&DAT_006515a0)[*(short *)(frame.result * 0x606 + 0x24 + DAT_00638ba8)] = 0;
    *(unsigned char *)(frame.result * 0x606 + 0x18 + DAT_00638ba8) = 0;
    *(unsigned short *)(frame.result * 0x606 + 0x506 + DAT_00638ba8) = 0;
    *(unsigned short *)(frame.result * 0x606 + 0x78 + DAT_00638ba8) = 0;
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        FUN_00532960(0, frame.result, 5, (int)*(short *)(frame.result * 0x606 + 0x78 + DAT_00638ba8), 0);
    }
    *(short *)(frame.result * 0x606 + 0x74 + DAT_00638ba8) =
        *(short *)(frame.result * 0x606 + 0x74 + DAT_00638ba8) & 0xffffffef;
    *(unsigned short *)(frame.result * 0x606 + 6 + DAT_00638ba8) = 0x85;
    (&DAT_006515fa)[param_2 * 0x62]++;

    if ((&DAT_0069eb3b)[*(short *)(frame.result * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 0) {
        *(unsigned char *)(frame.result * 0x606 + 0x7e + DAT_00638ba8) = 5;
        if (DAT_0066dc37 == 1) {
            *(unsigned char *)(frame.result * 0x606 + 0x7e + DAT_00638ba8) = 0x14;
        }
        goto session_flags;
    }
session_flags:
    ;
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != param_2)) goto skip_session;
    if (DAT_00645d00 == frame.result) {
        FUN_00482840(0xffff, 1);
        FUN_004823f0(0, 1);
    }
skip_session:
    ;
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
        FUN_00532960(1, frame.result, 0x70, (int)*(short *)(frame.result * 0x606 + 6 + DAT_00638ba8),
            *(unsigned char *)(frame.result * 0x606 + 0x514 + DAT_00638ba8));
    }
}
