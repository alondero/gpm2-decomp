// MATCH: exact
// Oracle function at virtual address 0x0040f060.

extern unsigned int page_choice_1;
extern unsigned char toolbar_choices;
extern unsigned char DAT_006ba681;
extern unsigned char DAT_006ba6e0;
extern unsigned char DAT_006ba6e1;

void move_toolbar_icon(char step)
{
    DAT_006ba6e0 = (&toolbar_choices)[page_choice_1 * 2];
    DAT_006ba6e1 = (&DAT_006ba681)[page_choice_1 * 2];
    (&toolbar_choices)[page_choice_1 * 2] = (&toolbar_choices)[(step + page_choice_1) * 2];
    (&DAT_006ba681)[page_choice_1 * 2] = (&DAT_006ba681)[(step + page_choice_1) * 2];
    (&toolbar_choices)[(step + page_choice_1) * 2] = DAT_006ba6e0;
    (&DAT_006ba681)[(step + page_choice_1) * 2] = DAT_006ba6e1;
    page_choice_1 = page_choice_1 + step;
}
