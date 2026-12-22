// MATCH: exact
// Oracle function at virtual address 0x004278d0.

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
int FUN_004279b0(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

int FUN_004278d0(int param_1)
{
    struct {
        int second;
        int first;
        int uVar1;
        int iVar2;
        int result;
    } s;

    s.iVar2 = FUN_004279b0();
    s.uVar1 = (&DAT_006adb21)[s.iVar2 * 0xae];
    s.first = FUN_004417d0(s.uVar1, 1);
    (&DAT_006adb22)[(s.first - 1) * 0xae] = 2;
    s.second = FUN_004417d0(s.uVar1, 0);
    (&DAT_006adb22)[(s.second - 1) * 0xae] = 1;
    (&DAT_006adb21)[param_1 * 0xae] = s.uVar1;
    (&DAT_006adb22)[param_1 * 0xae] = 0;
    s.result = s.iVar2;
    if (s.result >= 0) {
    }
    return s.result;
}
