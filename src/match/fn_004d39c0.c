// MATCH: exact
// Oracle function at virtual address 0x004d39c0.

extern unsigned int page_choice_2;
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004d39c0(void)
{
    unsigned int local_8;

    if (page_choice_2 != 0) {
        local_8 = 0xb;
        page_choice_2 = 0;
    }
    else {
        local_8 = 0xf;
        page_choice_2 = 1;
    }
    draw_line(0x222, 0x136, 0x227, 0x136, local_8);
    show_area(0x222, 0x136, 5, 1);
}
