// MATCH: exact
// Oracle function at virtual address 0x00407ee0.

extern unsigned int saved_screen;
extern unsigned int framebuffer;
int memcpy();

void FUN_00407ee0(int param_1, int param_2)
{
    struct {
        int rows;
        int destination;
        int source;
    } f;

    f.source = saved_screen;
    f.destination = framebuffer;
    f.rows = param_2 - param_1;
    f.source = param_1 * 0x280 + saved_screen;
    f.destination = param_1 * 0x280 + framebuffer;
    memcpy((void *)f.destination, (void *)f.source, f.rows * 0x280);
}
