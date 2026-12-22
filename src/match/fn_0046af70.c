// MATCH: exact
// Oracle function at virtual address 0x0046af70.

extern unsigned int DAT_00680f60;
extern unsigned int page_button_pictures;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_0046af70(int param_1)
{
    if (param_1 != 0) {
        restore_area(8, 0xca, 0xe, 0xaa);
    }
    draw_picture(1, 8, DAT_00680f60, 0x10, 0xc, page_button_pictures + 0x9060);
    if (param_1 != 0) {
        show_area(8, 0xca, 0xe, 0xaa);
    }
}
