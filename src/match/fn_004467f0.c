// MATCH: exact
// Oracle function at virtual address 0x004467f0.

extern unsigned char DAT_0069c8b8;
extern char DAT_0069eb3b[];
extern char DAT_0069f98a[];
extern int DAT_00715090;
extern char DAT_00716256;
extern int FUN_00406e20();
extern int FUN_00444910();
extern int FUN_004449a0();
extern int FUN_00446130();
extern int FUN_00446680();

void FUN_004467f0(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00715090) {
    case 0:
        _f.local_8 = FUN_004449a0(0);
        *(char *)(DAT_0069eb3b + _f.local_8 * 0xe78) = 0;
        *(char *)(DAT_0069eb3b + DAT_0069c8b8 * 0xe78) = 1;
        *(char *)(DAT_0069f98a + DAT_0069c8b8 * 0xe78) = DAT_00716256;
        FUN_00444910();
    case 1:
        FUN_00406e20(4);
        FUN_00446130();
        return;
    default:
        _f.local_4 = DAT_0069c8b8;
        DAT_0069c8b8 = DAT_00715090 - 2;
        if (DAT_0069c8b8 != _f.local_4) {
            FUN_00446680(_f.local_4, 1);
            FUN_00446680(DAT_0069c8b8, 1);
        }
        return;
    }
}
