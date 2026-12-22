// MATCH: exact
// Oracle function at virtual address 0x0046daa0.

extern int DAT_0057b2ee;
extern char DAT_0069f4ec[];
extern char DAT_006b4780[];
extern int FUN_00456dc0();
extern int FUN_00506c40();

void FUN_0046daa0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_38;
        int local_34;
        char local_30[44];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (int)_f.local_30;
    _f.local_34 = (int)(DAT_006b4780 + (param_2 + 0) * 0x90 + param_1 * 0x1b0);
    if (DAT_0057b2ee != 0) {
        *(char *)(_f.local_4) = (char)param_1;
        _f.local_4++;
        *(char *)(_f.local_4) = (char)param_2;
        _f.local_4++;
        for (_f.local_38 = 0; _f.local_38 < 0x13; _f.local_38++) {
            *(char *)(_f.local_4) = FUN_00456dc0(param_1, param_2, _f.local_38, 0, 2);
            _f.local_4++;
            *(char *)(_f.local_4) = *(char *)(_f.local_34 + _f.local_38 * 2 + 0x2e);
            _f.local_4++;
        }
        *(int *)(_f.local_4) = *(int *)(DAT_0069f4ec + param_1 * 0xe78);
        FUN_00506c40(0x68, 0, 0xfe, 0, (int)_f.local_30, 0x2c);
    }
}
