// MATCH: exact
// Oracle function at virtual address 0x0048a030.

extern short car_count;
extern unsigned short race_flags;
int FUN_0048a090(unsigned char car);

void FUN_0048a030(void)
{
    unsigned char i;

    i = 0;
    if ((race_flags & 8) != 0) {
        for (i = 0; (short)(unsigned short)i < car_count; i++) {
            FUN_0048a090(i);
        }
    }
}
