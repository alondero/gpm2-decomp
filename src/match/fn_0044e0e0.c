// MATCH: exact
// Oracle function at virtual address 0x0044e0e0.

extern int DAT_00717608;
int start_page();
int activate_window();

void open_page(int draw, int handler, int key_handler)
{
    DAT_00717608 = 1;
    activate_window(0);
    start_page(draw, handler, key_handler, 1);
}
