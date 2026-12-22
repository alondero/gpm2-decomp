// MATCH: exact
// Oracle function at virtual address 0x005166c0.

extern short race_team;
extern short focus_car;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern short DAT_0067db2c;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
int team_car();
void FUN_00518b90();
void FUN_0050c2f0();
void FUN_0052bcb0();
void FUN_00480420();
void resume_race_clock();

void FUN_005166c0()
{
    focus_car = team_car(page_choice_2, page_choice_1);
    DAT_0067db2c = page_choice_2;
    race_team = page_choice_1;
    control_pictures = page_button_pictures;
    FUN_00518b90();
    FUN_0050c2f0();
    if (DAT_0067d9d6 != 0) {
        FUN_0052bcb0();
    } else {
        FUN_00480420();
    }
    if (DAT_0067db2b != 0) {
        resume_race_clock();
    }
}
