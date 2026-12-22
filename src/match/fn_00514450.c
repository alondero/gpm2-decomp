// MATCH: exact
extern int pressed_key;
extern int active_control;
int FUN_00450060();
void FUN_00514fd0();

void FUN_00514450()
{
    if (pressed_key == 0x20 && FUN_00450060(2) == 0) {
        active_control = 2;
        FUN_00514fd0();
        pressed_key = 0;
    }
}
