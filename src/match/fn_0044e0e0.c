// MATCH: exact
// Oracle function at virtual address 0x0044e0e0.

extern int DAT_00717608;
int FUN_0044e120();
int activate_window();

void open_page(int a1, int a2, int a3)
{
    DAT_00717608 = 1;
    activate_window(0);
    FUN_0044e120(a1, a2, a3, 1);
}
