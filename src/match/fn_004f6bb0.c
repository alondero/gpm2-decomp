// MATCH: exact
// Oracle function at virtual address 0x004f6bb0.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_0058abc8[];
extern char DAT_0058abcc[];
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern int DAT_0071b33c;
extern int FUN_004a1450();
extern int FUN_004f58c0();
extern int FUN_004f5fd0();
extern int FUN_004f7070();
extern int FUN_004f86d0();
extern int FUN_004f8830();
extern int FUN_00532960();

void FUN_004f6bb0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = FUN_004f58c0(7);
    _f.local_4 = 4;
    if (_f.local_8 != -1) {
        FUN_004f86d0(_f.local_8);
        if (*(int *)(DAT_0058abc8 + DAT_0071b33c * 0x555a) != 0 && *(int *)(DAT_0058abcc + DAT_0071b33c * 0x555a) != 0) {
            FUN_004f7070(param_1, param_2, 1);
            if (param_2 == 0) {
                FUN_004a1450();
                FUN_004f5fd0();
            }
        }
        FUN_004f8830();
    }
    if (DAT_0057b2ee != 0 && DAT_0057b2ee == 2 && DAT_0057b2e6 == 0 && (DAT_0066d40a != 0 || DAT_0066dc37 == 5)) {
        _f.local_c = _f.local_4;
        _f.local_4--;
        if (_f.local_c == 0) {
            _f.local_4 = 4;
            FUN_00532960(0, param_1, 0x6a, 0, 0);
        }
    }
}
