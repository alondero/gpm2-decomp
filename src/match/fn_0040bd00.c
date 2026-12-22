// MATCH: exact
// Oracle function at virtual address 0x0040bd00.

extern int pressed_key;
int FUN_00409c40();

void FUN_0040bd00()
{
    FUN_00409c40(pressed_key);
    pressed_key = 0;
}
