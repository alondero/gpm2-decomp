// MATCH: exact
// Oracle function at virtual address 0x00454e70.

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char DAT_006b2250;
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);

int FUN_00454e70(unsigned int param_1)
{
    struct {
        int call_result;
        int outer;
        int total;
        int saved_998;
        int saved_994;
    } s;

    s.outer = 0xb;
    s.saved_994 = page_choice_1;
    s.saved_998 = page_choice_2;
    s.total = 0;
    page_choice_1 = param_1;
    for (; s.outer < 0x13; s.outer = s.outer + 1) {
        for (page_choice_2 = 0; (int)page_choice_2 < 3; page_choice_2 = page_choice_2 + 1) {
            s.call_result = fitted_part(page_choice_1, page_choice_2, s.outer, 0, 2);
            s.total = s.total + *(int *)(&DAT_006b2250 + (s.outer * 0x10 + s.call_result) * 6);
        }
    }
    page_choice_1 = s.saved_994;
    page_choice_2 = s.saved_998;
    return s.total;
}
