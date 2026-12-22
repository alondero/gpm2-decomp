// MATCH: exact
// Oracle function at virtual address 0x0040afc0.

extern unsigned int DAT_006dd4f4;

void FUN_0040afc0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    struct {
        int x;
        int pointer;
        int base;
        int y;
    } f;

    f.base = DAT_006dd4f4;
    for (f.y = param_2; f.y < (param_4 + sizeof(char) - 1); f.y = f.y + 1) {
        for (f.x = param_1; f.x < param_3; f.x = f.x + 1) {
            f.pointer = f.y * 5 * 0x80 + f.base + (f.x * 1);
            if (*(unsigned char *)f.pointer == 0x3f) {
                *(unsigned char *)f.pointer = 0xe;
            }
            else if (*(unsigned char *)f.pointer == 0xe) {
                *(unsigned char *)f.pointer = 0x3f;
            }
            else if (*(unsigned char *)f.pointer == 10) {
                *(unsigned char *)f.pointer = 0xb;
            }
            else if (*(unsigned char *)f.pointer == 0xb) {
                *(unsigned char *)f.pointer = 10;
            }
        }
    }
}
