// MATCH: exact
// Oracle function at virtual address 0x004d1630.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f968;
extern unsigned char DAT_0069f96a;
extern unsigned char DAT_0069f96c;
extern unsigned char DAT_0069f96e;
int rand();

void FUN_004d1630(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if ((&DAT_0069eb3b)[local_8 * 0xe78] != 2) {
            *(short *)(&DAT_0069f968 + local_8 * 0xe78) = (rand() * 10) / 0x7fff - 5;
            *(short *)(&DAT_0069f96a + local_8 * 0xe78) = (rand() * 10) / 0x7fff - 5;
            *(short *)(&DAT_0069f96c + local_8 * 0xe78) = (rand() * 10) / 0x7fff - 5;
            *(short *)(&DAT_0069f96e + local_8 * 0xe78) = (rand() * 10) / 0x7fff - 5;
        }
    }
}
