// MATCH: exact
// Oracle function at virtual address 0x004f1dc0.

unsigned int FUN_004f1d00(unsigned int param_1, int param_2, unsigned int step);
unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int FUN_004f1dc0(unsigned int price, int param_2, unsigned int step)
{
    if (param_2 >= 0) {
        price = FUN_004f1d00(price, param_2, step);
    }
    else {
        price = discounted_price(price, -param_2, step);
    }
    return price;
}
