// MATCH: exact
// Oracle function at virtual address 0x0046aad0.

extern unsigned int ballast_marker_y;
extern unsigned int brake_marker_x;
extern unsigned char page_text;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char DAT_006b4796;
extern unsigned char DAT_006b4798;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006b47ac;
extern unsigned char DAT_006b47f2;
extern unsigned char DAT_006b47f6;
int find_control(int value);
int sprintf();

void fill_setup_fields(void)
{
    int control;

    brake_marker_x = (*(short *)(&DAT_006b47ac + page_choice_1 * 0x1b0 + page_choice_2 * 0x90) *
        0x1fc) / 0x80 + 0x18;
    ballast_marker_y = 0x152 - *(short *)(&DAT_006b47f2 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0);
    control = find_control(4);
    sprintf(&page_text + control * 0x32, "%d",
        (int)*(short *)(&DAT_006b47aa + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
    control = find_control(0x2a);
    sprintf(&page_text + control * 0x32, "%d",
        (int)*(short *)(&DAT_006b47f6 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
    control = find_control(0x17);
    sprintf(&page_text + control * 0x32, "%d",
        (int)*(short *)(&DAT_006b4798 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
    control = find_control(0xd);
    sprintf(&page_text + control * 0x32, "%d",
        (int)*(short *)(&DAT_006b4796 + page_choice_2 * 0x90 + page_choice_1 * 0x1b0));
}
