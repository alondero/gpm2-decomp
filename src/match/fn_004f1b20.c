// MATCH: exact
// Oracle function at virtual address 0x004f1b20.

#include "supplier.h"

unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int fuel_price(int supplier, int races)
{
    int value_2;
    int the_scaled;

    the_scaled = (races - 8) / 8 * 5;
    value_2 = fuel_suppliers[supplier].price;
    value_2 = discounted_price(value_2, the_scaled, 0xfa);
    return value_2;
}
