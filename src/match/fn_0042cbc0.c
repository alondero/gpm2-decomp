// MATCH: exact
// Oracle function at virtual address 0x0042cbc0.

extern int DAT_006be73c;
int load_file();

void load_main_buttons()
{
    load_file("mainbutt.edy", DAT_006be73c, 0xce40);
}
