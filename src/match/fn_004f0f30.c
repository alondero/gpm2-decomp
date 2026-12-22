// MATCH: exact
// Oracle function at virtual address 0x004f0f30.

extern unsigned char DAT_006bec30;
unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int FUN_004f0f30(int param_1, int param_2)
{
    struct {
        int scaled;
        int value;
    } f;

    f.scaled = (param_2 - 8) / 8 * 5;
    f.value = *(int *)(&DAT_006bec30 + param_1 * 0x24);
    f.value = discounted_price(f.value, f.scaled, 0xfa);
    return f.value;
}
