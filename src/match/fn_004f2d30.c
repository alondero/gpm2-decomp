// MATCH: exact
// Oracle function at virtual address 0x004f2d30.

#include "supplier.h"

unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int security_price(int supplier, int races)
{
    unsigned int value_2;
    int the_scaled;

    the_scaled = (races - 8) / 4 * 2;
    value_2 = security_firms[supplier].price;
    value_2 = discounted_price(value_2, the_scaled, 0xfa);
    return value_2;
}
