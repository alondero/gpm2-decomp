// MATCH: exact
// Oracle function at virtual address 0x004d6d80.

extern unsigned int network_player;
extern unsigned int DAT_005c9490;
extern unsigned char DAT_005c94a0;
extern unsigned char DAT_005c94a4;
extern unsigned char DAT_005c94a8;
int FUN_0044ead0(unsigned int param_1);
int FUN_004d6240(void);
int FUN_004d6b20(int param_1);
int rand();

void FUN_004d6d80(void)
{
    int count;

    if (network_player == 0) {
        count = FUN_004d6b20(DAT_005c9490);
        if (count >= 1) {
            if (count <= 4) {
                count = count - 1;
                do {
                    *(int *)(&DAT_005c94a0 + DAT_005c9490 * 0xc) = ((rand() * 0x4b) / 0x7fff) * 8 + 0x14;
                    *(int *)(&DAT_005c94a4 + DAT_005c9490 * 0xc) = ((rand() * 0x34) / 0x7fff) * 8 + 10;
                    *(int *)(&DAT_005c94a8 + DAT_005c9490 * 0xc) = 100;
                } while (FUN_004d6b20(DAT_005c9490) != 0);
                DAT_005c9490 = count;
                FUN_004d6240();
                FUN_0044ead0(0);
            }
        }
    }
}
