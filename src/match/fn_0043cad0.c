// MATCH: exact
// Oracle function at virtual address 0x0043cad0.

extern unsigned char DAT_005c80e0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb44;
extern unsigned char DAT_0069eb45;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069f98a;
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int rand();

void FUN_0043cad0(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if ((&DAT_0069eb3b)[local_8 * 0xe78] == 1) {
            (&DAT_0069eb50)[local_8 * 0xe78] = 5;
            (&DAT_0069eb44)[local_8 * 0xe78] = 5;
            (&DAT_0069eb45)[local_8 * 0xe78] = 5;
            (&DAT_0069eb3c)[local_8 * 0xe78] = 5;
            (&DAT_0069eb48)[local_8 * 0xe78] = 5;
            *(unsigned short *)(&DAT_005c80e0 + local_8 * 2) = 0;
            if ((&DAT_0069f98a)[local_8 * 0xe78] != 0) {
                FUN_004de2e0(local_8, 0, 0xe, 4, (rand() * 5) / 0x7fff, -1);
                FUN_004de2e0(local_8, 0, 0xe, 1, (rand() * 5) / 0x7fff, -1);
                FUN_004de2e0(local_8, 0, 0xe, 0, (rand() * 5) / 0x7fff, -1);
                FUN_004de2e0(local_8, 0, 8, 0, (rand() * 5) / 0x7fff, -1);
            }
        }
    }
}
