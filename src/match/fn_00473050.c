// MATCH: exact
// Oracle function at virtual address 0x00473050.

int toggle_control();
int set_controls_on();

void FUN_00473050(int a1, int a2, int a3, int a4)
{
    set_controls_on(a1, a2, 0, a4);
    toggle_control(a3, a4);
}
