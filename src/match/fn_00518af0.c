// MATCH: exact
// Oracle function at virtual address 0x00518af0.

int close_panel();
int push_window();
int pop_window();
int FUN_005185a0();
int FUN_00523390();
int FUN_005270a0();
int FUN_00527fb0();
int FUN_00533b50();

void FUN_00518af0()
{
    push_window(0);
    close_panel(0);
    pop_window();
    FUN_005270a0();
    FUN_00523390();
    FUN_00533b50();
    FUN_005185a0();
    FUN_00527fb0();
}
