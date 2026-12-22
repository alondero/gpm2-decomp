// MATCH: exact
// Oracle function at virtual address 0x0040f060.

extern unsigned int page_choice_1;
extern unsigned char DAT_006ba680;
extern unsigned char DAT_006ba681;
extern unsigned char DAT_006ba6e0;
extern unsigned char DAT_006ba6e1;

void FUN_0040f060(char param_1)
{
    DAT_006ba6e0 = (&DAT_006ba680)[page_choice_1 * 2];
    DAT_006ba6e1 = (&DAT_006ba681)[page_choice_1 * 2];
    (&DAT_006ba680)[page_choice_1 * 2] = (&DAT_006ba680)[(param_1 + page_choice_1) * 2];
    (&DAT_006ba681)[page_choice_1 * 2] = (&DAT_006ba681)[(param_1 + page_choice_1) * 2];
    (&DAT_006ba680)[(param_1 + page_choice_1) * 2] = DAT_006ba6e0;
    (&DAT_006ba681)[(param_1 + page_choice_1) * 2] = DAT_006ba6e1;
    page_choice_1 = page_choice_1 + param_1;
}
