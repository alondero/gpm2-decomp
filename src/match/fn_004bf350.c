// MATCH: exact
// Oracle function at virtual address 0x004bf350.

#include "team.h"

extern short race_index;
extern unsigned char season_number;
extern unsigned char DAT_006bec2e;
extern unsigned char DAT_006bec30;
extern unsigned char DAT_006dfa4e;
extern unsigned char DAT_006dfa50;
extern unsigned char DAT_006e8b30;
int add_news(unsigned int story, unsigned int param_2, unsigned int param_3);
unsigned int FUN_004f1d00(unsigned int param_1, int param_2, unsigned int step);
int rand();

void FUN_004bf350(void)
{
    struct {
        int sVar1;
        int i;
        int roll;
        int uVarT;
        int roll_2;
        int uVar3;
        int security_adviser;
        int sVar2;
        int uVar4;
    } s;

    for (s.i = 0; s.i < 5; s.i++) {
        s.uVarT = *(unsigned int *)(&DAT_006e8b30 + s.i * 0x24);
        *(unsigned int *)(&DAT_006e8b30 + s.i * 0x24) = FUN_004f1d00(s.uVarT, 2, 0xfa);
        s.uVarT = *(unsigned int *)(&DAT_006bec30 + s.i * 0x24);
        *(unsigned int *)(&DAT_006bec30 + s.i * 0x24) = FUN_004f1d00(s.uVarT, 2, 0xfa);
    }
    s.security_adviser = (unsigned int)teams[0].security_adviser;
    s.sVar1 = *(short *)(&DAT_006dfa4e + s.security_adviser * 0x24);
    s.sVar2 = *(short *)(&DAT_006bec2e + (unsigned int)teams[0].tyre_supplier * 0x24);
    for (s.i = 0; s.i < 5; s.i++) {
        s.roll = (rand() * 5) / 0x7fff;
        s.roll_2 = (rand() * 5) / 0x7fff;
        s.uVar4 = *(unsigned int *)(&DAT_006bec30 + s.roll * 0x24);
        *(unsigned int *)(&DAT_006bec30 + s.roll * 0x24) = *(unsigned int *)(&DAT_006bec30 + s.roll_2 * 0x24);
        *(unsigned int *)(&DAT_006bec30 + s.roll_2 * 0x24) = s.uVar4;
        s.uVar3 = *(short *)(&DAT_006bec2e + s.roll * 0x24);
        *(unsigned short *)(&DAT_006bec2e + s.roll * 0x24) = *(unsigned short *)(&DAT_006bec2e + s.roll_2 * 0x24);
        *(unsigned short *)(&DAT_006bec2e + s.roll_2 * 0x24) = s.uVar3;
    }
    for (s.i = 0; s.i < 5; s.i++) {
        s.roll = (rand() * 5) / 0x7fff;
        s.roll_2 = (rand() * 5) / 0x7fff;
        s.uVar4 = *(unsigned int *)(&DAT_006dfa50 + s.roll * 0x24);
        *(unsigned int *)(&DAT_006dfa50 + s.roll * 0x24) = *(unsigned int *)(&DAT_006dfa50 + s.roll_2 * 0x24);
        *(unsigned int *)(&DAT_006dfa50 + s.roll_2 * 0x24) = s.uVar4;
        s.uVar3 = *(short *)(&DAT_006dfa4e + s.roll * 0x24);
        *(unsigned short *)(&DAT_006dfa4e + s.roll * 0x24) = *(unsigned short *)(&DAT_006dfa4e + s.roll_2 * 0x24);
        *(unsigned short *)(&DAT_006dfa4e + s.roll_2 * 0x24) = s.uVar3;
    }
    if ((season_number != 9) || (race_index != 0)) {
        if (s.security_adviser < 5) {
            if (s.sVar1 < *(short *)(&DAT_006dfa4e + s.security_adviser * 0x24)) {
                add_news(0x2a, 0, 0);
            }
            else if (*(short *)(&DAT_006dfa4e + s.security_adviser * 0x24) < s.sVar1) {
                add_news(0x2b, 0, 0);
            }
        }
        if (*(short *)(&DAT_006bec2e + (unsigned int)teams[0].tyre_supplier * 0x24) != s.sVar2) {
            add_news(0x1e, 0, 0);
        }
    }
}
