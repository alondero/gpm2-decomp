// MATCH: exact
// Oracle function at virtual address 0x00441aa0.

extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
extern unsigned int _DAT_00697430;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00441aa0(int param_1, int param_2)
{
    if (param_2 != 0) {
        FUN_00409ad0(200, param_1 * 0x12 + 100, 100, 0x10, 0x700);
    }
    if (param_1 == _DAT_00697430) {
        draw_text((&PTR_s_xxxxxxxxxx_007160f0)[param_1], 200, param_1 * 0x12 + 100, 0);
    }
    else {
        draw_text((&PTR_s_Fair_0071cd30)[param_1], 200, param_1 * 0x12 + 100, 0);
    }
    if (param_2 != 0) {
        show_area(200, param_1 * 0x12 + 100, 100, 0x10);
    }
}
