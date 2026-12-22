// MATCH: exact
// Oracle function at virtual address 0x00411cd0.

extern int menu_strip_file;
int load_file();

void load_menu_strip()
{
    load_file("mtcstrip.pcx", &menu_strip_file, 0x1f40);
}
