// MATCH: exact
// Oracle function at virtual address 0x004f55b0.

extern unsigned char DAT_0071b320;
extern unsigned int DAT_0071b324;
int activate_window(int window);
int show_window(int window);

void show_windows(void)
{
    int i;

    i = 1;
    if (DAT_0071b320 != 0) {
        for (; i < 7; i = i + 1) {
            show_window(i);
        }
    }
    activate_window(DAT_0071b324);
}
