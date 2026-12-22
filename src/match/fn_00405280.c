// MATCH: exact
// Oracle function at virtual address 0x00405280.

extern unsigned int DAT_006dd4f4;
extern unsigned char DAT_006dfb08;

void FUN_00405280(int param_1, int param_2, int param_3)
{
    struct {
        char *position;
        int x;
        int y;
    } f;

    f.position = (char *)DAT_006dd4f4;
    f.x = param_1;
    f.y = param_2;
    f.position = f.position + (f.y * 0x280 + f.x);
    do {
        *f.position = DAT_006dfb08;
        f.position = f.position + 0x280;
        --param_3;
    } while (0 < param_3);
}
