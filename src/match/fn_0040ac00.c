// MATCH: exact
// Oracle function at virtual address 0x0040ac00.

extern int DAT_006be730;
extern int DAT_006be734;
extern char DAT_006dc708;
extern int DAT_006e89f0;
extern int DAT_006f7340;
extern char DAT_006f737c;
extern char DAT_00713d50[];
extern char DAT_00713d54[];
extern char DAT_00713d58[];
extern char DAT_00713d5c[];
extern char DAT_00713d60[];
extern int FUN_00403630();

int FUN_0040ac00(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_006be730;
    _f.local_8 = DAT_006be734;
    for (_f.local_c = 0; _f.local_c < 0xf; _f.local_c++) {
        if (*(int *)(DAT_00713d50 + _f.local_c * 0x14) == 0 && *(int *)(DAT_00713d54 + _f.local_c * 0x14) == 0) {
            return 0x270f;
        }
        if ((char)FUN_00403630(*(int *)(DAT_00713d50 + _f.local_c * 0x14), *(int *)(DAT_00713d54 + _f.local_c * 0x14), *(int *)(DAT_00713d58 + _f.local_c * 0x14), *(int *)(DAT_00713d5c + _f.local_c * 0x14)) == 1) {
            DAT_006f737c = 0;
            if (DAT_006dc708 == 1 && (DAT_006f7340 + 0) < _f.local_c) {
                DAT_006f737c = 1;
                DAT_006e89f0 = *(int *)(DAT_00713d60 + _f.local_c * 0x14);
                return 7;
            }
            else {
                return _f.local_c;
            }
        }
    }
    return 0x270f;
}
