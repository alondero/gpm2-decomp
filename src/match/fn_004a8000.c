// MATCH: exact
// Oracle function at virtual address 0x004a8000.

extern int page_choice_1;
extern int scratch_buffer;
extern unsigned char DAT_00718794;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_004a8000(void)
{
    restore_area(page_choice_1, 100, 0x46, 0x3c);
    draw_picture(DAT_00718794, page_choice_1, 100, 0x46, 0x3c, scratch_buffer);
    DAT_00718794++;

    if (DAT_00718794 == 6) {
        DAT_00718794 = 0;
    }
    show_area(page_choice_1, 100, 0x46, 0x3c);
}
