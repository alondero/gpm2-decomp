// MATCH: exact
// Oracle function at virtual address 0x004d0200.

extern unsigned char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b47ae;
extern unsigned char DAT_006b47fa;
int FUN_00430bb0(int param_1, int param_2);
unsigned char FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned char * FUN_004c9950(int param_1, int param_2);

void FUN_004d0200(int param_1, int param_2, int param_3)
{
    int pp;
    int mm;

    *(unsigned short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0) = param_3;
    FUN_00430bb0(param_1, param_2);
    for (pp = 0; pp < 0x13; pp = pp + 1) {
        mm = FUN_004c9950(param_1, pp);
        mm = (unsigned int)(unsigned char)(&DAT_0069f16c)[mm + pp * 0x10 + param_1 * 0xe78];
        if ((int)*(char *)((int)&DAT_0069ced4 + pp) < mm) {
            mm = (unsigned int)*(char *)((int)&DAT_0069ced4 + pp);
        }
        FUN_00456dc0(param_1, param_2, pp, mm, 1);
        *(unsigned short *)(&DAT_006b47ae + (((&pp)[0] * 2 + param_1 * 0x1b0) + param_2 * 0x90)) = 100;
    }
}
