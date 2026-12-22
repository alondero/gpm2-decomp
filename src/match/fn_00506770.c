// MATCH: exact
// Oracle function at virtual address 0x00506770.

extern int link_extra_handler;

void FUN_00506770(int a1)
{
    link_extra_handler = a1;
}
