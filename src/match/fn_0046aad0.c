// MATCH: exact
// Oracle function at virtual address 0x0046aad0.

extern unsigned int DAT_00680f60;
extern unsigned int DAT_0068118c;
extern unsigned char page_text;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char DAT_006b4796;
extern unsigned char DAT_006b4798;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006b47ac;
extern unsigned char DAT_006b47f2;
extern unsigned char DAT_006b47f6;
extern unsigned char DAT_00717c68;
extern unsigned char DAT_00717c6c;
extern unsigned char DAT_00717c70;
extern unsigned char DAT_00717c74;
int find_control(int value);
int sprintf();

void fill_setup_fields(void)
{
    int control;

    DAT_0068118c = (*(short *)(&DAT_006b47ac + page_choice_1 * 0x1b0 + page_choice_2 * 0x90) *
        0x1fc) / 0x80 + 0x18;
    DAT_00680f60 = 0x152 - *(short *)(&DAT_006b47f2 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0);
    control = find_control(4);
    sprintf(&page_text + control * 0x32, &DAT_00717c68,
        (int)*(short *)(&DAT_006b47aa + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
    control = find_control(0x2a);
    sprintf(&page_text + control * 0x32, &DAT_00717c6c,
        (int)*(short *)(&DAT_006b47f6 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
    control = find_control(0x17);
    sprintf(&page_text + control * 0x32, &DAT_00717c70,
        (int)*(short *)(&DAT_006b4798 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
    control = find_control(0xd);
    sprintf(&page_text + control * 0x32, &DAT_00717c74,
        (int)*(short *)(&DAT_006b4796 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
}
