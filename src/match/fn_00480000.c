// MATCH: exact
// Oracle function at virtual address 0x00480000.

extern unsigned short race_flags;
extern unsigned int page_choice_1;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
int FUN_00480090(void);
int FUN_004a8720(void);
int FUN_00518b90(void);

void start_session(int param_1)
{
    int pp;
    int mm;
    int jj;
    int ww;

    pp = 0;
    ww = 0;
    mm = 0;
    jj = 0;
    if ((param_1 == 4) || (param_1 == 8)) {
        race_flags = 0;
    }
    else if (param_1 == 2) {
        race_flags = race_flags | 8;
    }
    FUN_004a8720();
    FUN_00518b90();
    control_pictures = page_button_pictures;
    page_choice_1 = param_1;
    FUN_00480090();
}
