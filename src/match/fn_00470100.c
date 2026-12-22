// MATCH: exact
// Oracle function at virtual address 0x00470100.

extern int DAT_0068039c;
extern int DAT_006803a0;
extern int DAT_006803a4;
extern int DAT_006803a8;
extern int DAT_006803ac;
extern int DAT_006803b0;
extern int DAT_006803c4;
extern char DAT_006803c9;
extern char DAT_006803d0[];
extern int DAT_00695f04;
extern int DAT_006be6f4;
extern int DAT_006be730;
extern int DAT_006be734;
extern char DAT_006e8ef0;
extern int DAT_00715078;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00404210(char);
extern int FUN_00406ec0();
extern int FUN_0044f520();
extern int FUN_00470270();
extern int FUN_00470430();
extern int strlen();

void FUN_00470100(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if ((DAT_006803a0 + 0) <= DAT_006be730 && (DAT_006803a8 + 0) >= DAT_006be730 && DAT_006803a4 <= DAT_006be734 && DAT_006803ac >= DAT_006be734) {
        _f.local_c = strlen((int)DAT_006803d0);
        _f.local_8 = DAT_006803b0;
        _f.local_4 = 0;
        DAT_0068039c = 0;
        while (_f.local_c-- >= 0 && _f.local_8 <= DAT_006be730) {
            DAT_0068039c = _f.local_4;
            _f.local_8 += FUN_00404210(*(char *)(DAT_006803d0 + _f.local_4++));
        }
        FUN_00470430((int)DAT_006803d0, DAT_006803c4 | 7);
        DAT_006803c9 = 0;
    }
    else {
        if ((DAT_006803c4 & 0x10) != 0) {
            DAT_00715078 = 0;
            FUN_00470270(1);
            if (DAT_006e8ef0 == 0xa) {
                if (DAT_00715090 != 0x270f) {
                    (*(int (*)())DAT_006be6f4)();
                    DAT_00715090 = 0x270f;
                }
                FUN_00406ec0();
            }
            else {
                if (DAT_00717610 != 0x270f) {
                    (*(int (*)())DAT_00695f04)();
                    DAT_00717610 = 0x270f;
                }
                FUN_0044f520();
            }
        }
    }
}
