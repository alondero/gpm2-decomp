// MATCH: exact
// Oracle function at virtual address 0x00459df0.

extern short DAT_00645d02;
extern int page_choice_1;
extern int page_choice_2;
int FUN_004f9db0(int param_1);
int FUN_0050bbd0(unsigned int param_1, int param_2);

unsigned int FUN_00459df0(int param_1)
{
    if (DAT_00645d02 == 5) {
        page_choice_2 = FUN_0050bbd0(page_choice_1, param_1 + 1);
        if (param_1 == page_choice_2) {
            return 0;
        }
        else {
            return 1;
        }
    }
    else if (DAT_00645d02 == 7) {
        page_choice_2 = FUN_004f9db0(page_choice_2);
        return 1;
    }
    else {
        page_choice_2 = page_choice_2 + 1;
        if (page_choice_2 == 3) {
            page_choice_2 = 0;
        }
        return 1;
    }
}
