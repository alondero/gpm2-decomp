// MATCH: exact
// Oracle function at virtual address 0x004bf350.

extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006bec2e;
extern unsigned char DAT_006bec30;
extern unsigned char DAT_006dfa4e;
extern unsigned char DAT_006dfa50;
extern unsigned char DAT_006e8b30;
int FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
unsigned int FUN_004f1d00(unsigned int param_1, int param_2, unsigned int param_3);
int rand();

void FUN_004bf350(void)
{
    struct {
        int sVar1;
        int local_24;
        int iVar6;
        int uVarT;
        int iVar7;
        int uVar3;
        int uVar5;
        int sVar2;
        int uVar4;
    } s;

    for (s.local_24 = 0; s.local_24 < 5; s.local_24++) {
        s.uVarT = *(unsigned int *)(&DAT_006e8b30 + s.local_24 * 0x24);
        *(unsigned int *)(&DAT_006e8b30 + s.local_24 * 0x24) = FUN_004f1d00(s.uVarT, 2, 0xfa);
        s.uVarT = *(unsigned int *)(&DAT_006bec30 + s.local_24 * 0x24);
        *(unsigned int *)(&DAT_006bec30 + s.local_24 * 0x24) = FUN_004f1d00(s.uVarT, 2, 0xfa);
    }
    s.uVar5 = (unsigned int)DAT_0069eb50;
    s.sVar1 = *(short *)(&DAT_006dfa4e + s.uVar5 * 0x24);
    s.sVar2 = *(short *)(&DAT_006bec2e + (unsigned int)DAT_0069eb3c * 0x24);
    for (s.local_24 = 0; s.local_24 < 5; s.local_24++) {
        s.iVar6 = (rand() * 5) / 0x7fff;
        s.iVar7 = (rand() * 5) / 0x7fff;
        s.uVar4 = *(unsigned int *)(&DAT_006bec30 + s.iVar6 * 0x24);
        *(unsigned int *)(&DAT_006bec30 + s.iVar6 * 0x24) = *(unsigned int *)(&DAT_006bec30 + s.iVar7 * 0x24);
        *(unsigned int *)(&DAT_006bec30 + s.iVar7 * 0x24) = s.uVar4;
        s.uVar3 = *(short *)(&DAT_006bec2e + s.iVar6 * 0x24);
        *(unsigned short *)(&DAT_006bec2e + s.iVar6 * 0x24) = *(unsigned short *)(&DAT_006bec2e + s.iVar7 * 0x24);
        *(unsigned short *)(&DAT_006bec2e + s.iVar7 * 0x24) = s.uVar3;
    }
    for (s.local_24 = 0; s.local_24 < 5; s.local_24++) {
        s.iVar6 = (rand() * 5) / 0x7fff;
        s.iVar7 = (rand() * 5) / 0x7fff;
        s.uVar4 = *(unsigned int *)(&DAT_006dfa50 + s.iVar6 * 0x24);
        *(unsigned int *)(&DAT_006dfa50 + s.iVar6 * 0x24) = *(unsigned int *)(&DAT_006dfa50 + s.iVar7 * 0x24);
        *(unsigned int *)(&DAT_006dfa50 + s.iVar7 * 0x24) = s.uVar4;
        s.uVar3 = *(short *)(&DAT_006dfa4e + s.iVar6 * 0x24);
        *(unsigned short *)(&DAT_006dfa4e + s.iVar6 * 0x24) = *(unsigned short *)(&DAT_006dfa4e + s.iVar7 * 0x24);
        *(unsigned short *)(&DAT_006dfa4e + s.iVar7 * 0x24) = s.uVar3;
    }
    if ((DAT_006adb1e != 9) || (DAT_0069eb24 != 0)) {
        if (s.uVar5 < 5) {
            if (s.sVar1 < *(short *)(&DAT_006dfa4e + s.uVar5 * 0x24)) {
                FUN_004e59b0(0x2a, 0, 0);
            }
            else if (*(short *)(&DAT_006dfa4e + s.uVar5 * 0x24) < s.sVar1) {
                FUN_004e59b0(0x2b, 0, 0);
            }
        }
        if (*(short *)(&DAT_006bec2e + (unsigned int)DAT_0069eb3c * 0x24) != s.sVar2) {
            FUN_004e59b0(0x1e, 0, 0);
        }
    }
}
