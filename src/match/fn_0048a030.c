// MATCH: exact
// Oracle function at virtual address 0x0048a030.

extern short car_count;
extern unsigned short race_flags;
int FUN_0048a090(unsigned char param_1);

void FUN_0048a030(void)
{
    unsigned char local_8;

    local_8 = 0;
    if ((race_flags & 8) != 0) {
        for (local_8 = 0; (short)(unsigned short)local_8 < car_count; local_8++) {
            FUN_0048a090(local_8);
        }
    }
}
