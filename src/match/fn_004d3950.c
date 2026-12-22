// MATCH: exact
// Oracle function at virtual address 0x004d3950.

extern unsigned int page_choice_2;
extern char s_INCORRECT_PASSWORD_0071a290[];
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);

void FUN_004d3950(void)
{
    unsigned int local_8;

    if (page_choice_2 != 0) {
        local_8 = 10;
        page_choice_2 = 0;
    }
    else {
        local_8 = 0xe0;
        page_choice_2 = 1;
    }
    draw_aligned_text(s_INCORRECT_PASSWORD_0071a290, 0x140, 0x104, local_8, 0, 0xc);
}
