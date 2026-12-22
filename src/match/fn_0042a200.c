// MATCH: exact
// Oracle function at virtual address 0x0042a200.

extern int DAT_00715ca4;
int show_test_page();

void show_next_test_page()
{
    show_test_page();
    DAT_00715ca4++;
}
