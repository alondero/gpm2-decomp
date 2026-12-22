// MATCH: exact
// Oracle function at virtual address 0x0048a030.

extern short DAT_0066d26a;
extern unsigned short DAT_0066e508;
int FUN_0048a090(unsigned char param_1);

void FUN_0048a030(void)
{
    unsigned char local_8;

    local_8 = 0;
    if ((DAT_0066e508 & 8) != 0) {
        for (local_8 = 0; (short)(unsigned short)local_8 < DAT_0066d26a; local_8++) {
            FUN_0048a090(local_8);
        }
    }
}
