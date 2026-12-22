// MATCH: exact
// Oracle function at virtual address 0x0050ab30.

extern int input_is_held;

void release_input()
{
    input_is_held = 0;
}
