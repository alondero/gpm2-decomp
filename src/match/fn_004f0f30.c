// MATCH: exact
// Oracle function at virtual address 0x004f0f30.

#include "supplier.h"

unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int FUN_004f0f30(int param_1, int param_2)
{
    int value_2;
    int the_scaled;

    the_scaled = (param_2 - 8) / 8 * 5;
    value_2 = tyre_suppliers[param_1].price;
    value_2 = discounted_price(value_2, the_scaled, 0xfa);
    return value_2;
}
