// MATCH: exact
// Oracle function at virtual address 0x004a2050.

typedef int code();

int fade_to_black(code *param_1);
int hide_windows(void);
int show_windows(void);

void FUN_004a2050(unsigned int param_1, int param_2)
{
    hide_windows();
    fade_to_black(param_1);
    if (param_2 != 0) {
        show_windows();
    }
}
