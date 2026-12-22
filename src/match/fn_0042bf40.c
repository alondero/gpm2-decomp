// MATCH: exact
// Oracle function at virtual address 0x0042bf40.

extern int icon_bar_pictures;
int load_file();

void load_icon_bar()
{
    load_file("hotbutts.edy", icon_bar_pictures, 0xd480);
}
