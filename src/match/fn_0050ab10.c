// MATCH: exact
// Oracle function at virtual address 0x0050ab10.

extern int input_is_held;

void hold_input()
{
    input_is_held = 1;
}
