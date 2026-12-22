// MATCH: exact
// Oracle function at virtual address 0x00407ee0.

extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
int memcpy();

void FUN_00407ee0(int param_1, int param_2)
{
    struct {
        int rows;
        int destination;
        int source;
    } f;

    f.source = DAT_006b75f0;
    f.destination = DAT_006dd4f4;
    f.rows = param_2 - param_1;
    f.source = param_1 * 0x280 + DAT_006b75f0;
    f.destination = param_1 * 0x280 + DAT_006dd4f4;
    memcpy((void *)f.destination, (void *)f.source, f.rows * 0x280);
}
