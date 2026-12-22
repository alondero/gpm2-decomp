// MATCH: exact
// Oracle function at virtual address 0x0048a030.

extern short car_count;
extern unsigned short race_flags;
int put_car_in_garage(unsigned char car);

void put_test_cars_in_pits(void)
{
    unsigned char i;

    i = 0;
    if ((race_flags & 8) != 0) {
        for (i = 0; (short)(unsigned short)i < car_count; i++) {
            put_car_in_garage(i);
        }
    }
}
