// MATCH: exact
// Oracle function at virtual address 0x00470430.

extern unsigned int DAT_0068039c;
extern unsigned int DAT_006803a0;
extern unsigned int DAT_006803a4;
extern unsigned int DAT_006803a8;
extern unsigned int DAT_006803ac;
extern unsigned int DAT_006803b0;
extern unsigned int DAT_006803b4;
extern unsigned char DAT_006dd4f8;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00404210(unsigned char param_1);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int strlen();

void FUN_00470430(char *param_1, unsigned int param_2)
{
    struct {
        int local_18;
        unsigned int local_14;
        int local_10;
        int y;
        int offset;
    } s;

    s.y = DAT_006803a4;
    if ((param_2 & 0x200) != 0) {
        s.offset = 0x1c;
    }
    else {
        s.offset = 0xe;
    }
    if ((param_2 & 0x100) != 0) {
        FUN_0049d850(DAT_006803a0 + 1, s.y, DAT_006803a8 - DAT_006803a0,
            DAT_006803ac - DAT_006803a4);
    }
    else {
        if ((param_2 & 0x20) == 0) {
            FUN_00409ad0(DAT_006803a0 + 1, DAT_006803a4, DAT_006803a8 - DAT_006803a0,
                DAT_006803ac - DAT_006803a4, 0x700);
        }
    }
    if ((param_2 & 0x80) == 0) {
        if ((param_2 & 1) != 0) {
            FUN_00405530(DAT_006803a0, DAT_006803a4, DAT_006803a8, DAT_006803a4, 0xb);
            FUN_00405530(DAT_006803a8, DAT_006803a4, DAT_006803a8, DAT_006803ac, 0xb);
            FUN_00405530(DAT_006803a8, DAT_006803ac, DAT_006803a0, DAT_006803ac, 10);
            FUN_00405530(DAT_006803a0, DAT_006803ac, DAT_006803a0, DAT_006803a4, 10);
        }
        else {
            FUN_00405530(DAT_006803a0, DAT_006803a4, DAT_006803a8, DAT_006803a4, 10);
            FUN_00405530(DAT_006803a8, DAT_006803a4, DAT_006803a8, DAT_006803ac, 10);
            FUN_00405530(DAT_006803a8, DAT_006803ac, DAT_006803a0, DAT_006803ac, 0xb);
            FUN_00405530(DAT_006803a0, DAT_006803ac, DAT_006803a0, DAT_006803a4, 0xb);
        }
    }
    if ((param_2 & 0x100) != 0) {
        FUN_0049d850(DAT_006803b0, DAT_006803b4 + 0xc, DAT_006803a8 - DAT_006803a0, 1);
    }
    else {
        if ((param_2 & 0x20) == 0) {
            FUN_00409ad0(DAT_006803b0, DAT_006803b4, DAT_006803a8 - DAT_006803b0, 1, 0x700);
        }
    }
    if ((param_2 & 4) != 0) {
        s.local_18 = DAT_006803b0;
        s.local_14 = DAT_0068039c;
        s.local_10 = 0;
        while (0 < (int)s.local_14--) {
            s.local_18 = s.local_18 + FUN_00404210(param_1[s.local_10++]);
        }
        if (strlen(param_1) <= DAT_0068039c) {
            s.local_10 = 5;
        }
        else {
            s.local_10 = FUN_00404210(param_1[DAT_0068039c]);
        }
        FUN_00405530(s.local_18, DAT_006803b4 + 0xc, s.local_10 + s.local_18, DAT_006803b4 + 0xc, 0xb);
    }
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(param_1, DAT_006803b0, DAT_006803b4, 0);
    if ((param_2 & 2) != 0) {
        FUN_0044d670(DAT_006803a0, DAT_006803a4, DAT_006803a8, DAT_006803ac);
    }
}
