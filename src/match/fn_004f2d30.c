// MATCH: exact
// Oracle function at virtual address 0x004f2d30.

extern unsigned char DAT_006dfa50;
unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int FUN_004f2d30(int param_1, int param_2)
{
    struct {
        int scaled;
        unsigned int value;
    } frame;

    frame.scaled = (param_2 - 8) / 4 * 2;
    frame.value = *(unsigned int *)(&DAT_006dfa50 + param_1 * 0x24);
    frame.value = discounted_price(frame.value, frame.scaled, 0xfa);
    return frame.value;
}
