// MATCH: exact
// Oracle function at virtual address 0x0042cbf0.

extern int large_buttons;
int load_file();

void load_large_buttons()
{
    load_file("mbex.edy", large_buttons, 0x3de0);
}
