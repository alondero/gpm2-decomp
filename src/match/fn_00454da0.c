// MATCH: exact
// Oracle function at virtual address 0x00454da0.

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char DAT_006b2250;
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);

int FUN_00454da0(unsigned int param_1)
{
    struct frame {
        int helper;
        int counter;
        int sum;
        int save99c;
        int save998;
        int save994;
    } f;

    f.counter = 0;
    f.save994 = page_choice_1;
    f.save998 = page_choice_2;
    f.save99c = page_choice_3;
    f.sum = 0;
    page_choice_1 = param_1;
    for (; f.counter <= 7; f.counter = f.counter + 1) {
        for (page_choice_2 = 0; page_choice_2 < 3; page_choice_2 = page_choice_2 + 1) {
            f.helper = fitted_part(page_choice_1, page_choice_2, f.counter, 0, 2);
            f.sum = f.sum + *(int *)(&DAT_006b2250 + (f.counter * 0x10 + f.helper) * 6);
        }
    }
    page_choice_1 = f.save994;
    page_choice_2 = f.save998;
    page_choice_3 = f.save99c;
    return f.sum;
}
