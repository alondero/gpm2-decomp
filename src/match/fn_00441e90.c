// MATCH: exact
// Oracle function at virtual address 0x00441e90.

extern unsigned char DAT_0069df01;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006f7344;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
extern unsigned int _DAT_0069c8c8;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00441e90(int param_1, int param_2)
{
    struct {
        int y;
        int x;
    } f;

    f.x = DAT_006e57a4 + 3;
    f.y = param_1 * 0x12 + 0x4e;
    if (param_2 != 0) {
        FUN_00409ad0(f.x, f.y, 0xd7, 0x10, 0x700);
    }
    if (_DAT_0069c8c8 == (param_1 + 0)) {
        DAT_006dd4f8 = 0xdc;
    }
    else {
        DAT_006dd4f8 = 0xb;
    }
    FUN_004039a0(&DAT_0069e890 + param_1 * 0x14, f.x + 0x1e, f.y, 0);
    if (_DAT_0069c8c8 == (param_1 + 0)) {
        FUN_004039a0((&PTR_s_xxxxxxxxxx_007160f0)[(char)(&DAT_0069df01)[param_1 * 0x20]], f.x + 0x8c,
            f.y, 0);
    }
    else {
        FUN_004039a0((&PTR_s_xxxxxxxxxx_00716050)[(char)(&DAT_0069df01)[param_1 * 0x20]], f.x + 0x8c,
            f.y, 0);
    }
    FUN_00405530(DAT_006e57a4, f.y + 0x10, DAT_006e57ac, f.y + 0x10, 0xe);
    FUN_004091c0(param_1, f.x, f.y, 0x10, 0x10, DAT_006f7344 + 0xa000);
    if (param_2 != 0) {
        FUN_0044d6a0(f.x, f.y, 0xd7, 0x10);
    }
}
