// MATCH: exact
// Oracle function at virtual address 0x004724d0.

extern unsigned char DAT_0069ec14;
extern unsigned char DAT_0069ec18;
extern unsigned char DAT_0069ec1c;
extern unsigned char DAT_0069ec20;
extern unsigned char DAT_0069ec24;
extern unsigned char DAT_0069ec28;

void FUN_004724d0(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        *(unsigned int *)(&DAT_0069ec14 + local_8 * 0xe78) = 0;
        *(unsigned int *)(&DAT_0069ec18 + local_8 * 0xe78) = 0;
        *(unsigned int *)(&DAT_0069ec1c + local_8 * 0xe78) = 0;
        *(unsigned int *)(&DAT_0069ec20 + local_8 * 0xe78) = 1;
        *(unsigned int *)(&DAT_0069ec24 + local_8 * 0xe78) = 1;
        *(unsigned int *)(&DAT_0069ec28 + local_8 * 0xe78) = 1;
    }
}
