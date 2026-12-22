// MATCH: exact
// Oracle function at virtual address 0x0044b490.

extern unsigned int DAT_0069c994;
extern unsigned char DAT_006e5740;
extern unsigned char DAT_006e5744;
extern unsigned int _DAT_006e5738;
extern unsigned int _DAT_006e5744;
extern unsigned int _DAT_006e5778;
extern unsigned int _DAT_006e5784;
extern unsigned int _DAT_006e57b8;
extern unsigned int _DAT_006e57c4;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_00450010(int param_1);
int FUN_00450270(int param_1, int param_2);
int FUN_00451620(int param_1, int param_2);

void FUN_0044b490(int param_1)
{
    int local_8;

    local_8 = 0;
    if (DAT_0069c994 == 2) {
        _DAT_006e5744 = 1;
        _DAT_006e5784 = 7;
        _DAT_006e57c4 = 7;
        _DAT_006e5738 = 0x400d;
        _DAT_006e5778 = 0x401b;
        FUN_00450010(2);
    }
    else {
        _DAT_006e5744 = 7;
        _DAT_006e5784 = 3;
        _DAT_006e57c4 = 5;
        _DAT_006e5738 = 0x401b;
        _DAT_006e5778 = 0x32;
        _DAT_006e57b8 = 0x31;
        FUN_00450270(2, 0);
    }
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
        *(int *)(&DAT_006e5740 + local_8 * 0x40) = *(int *)(&DAT_006e5744 + local_8 * 0x40) - 1;
    }
    if (param_1 != 0) {
        for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
            FUN_00406830(local_8, 0);
        }
        if (DAT_0069c994 == 2) {
            FUN_00451620(2, param_1);
        }
    }
}
