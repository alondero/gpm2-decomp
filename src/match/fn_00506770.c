// MATCH: exact
// Oracle function at virtual address 0x00506770.

extern int link_extra_handler;

void set_link_extra_handler(int a1)
{
    link_extra_handler = a1;
}
