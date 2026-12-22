// MATCH: exact
// Oracle function at virtual address 0x0051ed70.

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00647460;
extern char DAT_006adb34;
int FUN_005126f0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
int rand();

void FUN_0051ed70(int param_1, int param_2)
{
    if ((&DAT_006adb34)[*(short *)(param_2 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] + 2 < (rand() * 7) / 0x7fff) {
        *(unsigned short *)(param_2 * 0x606 + 6 + DAT_00638ba8) = 0x80;
        *(unsigned char *)(param_2 * 0x606 + 0x6a + DAT_00638ba8) = 0;
        *(unsigned short *)(param_2 * 0x606 + 0x62 + DAT_00638ba8) =
            *(unsigned short *)(param_2 * 0x606 + 10 + DAT_00638ba8);
        (&DAT_00647460)[param_2] = ((rand() * 3) / 0x7fff) + '\n';
        FUN_005126f0(param_2, param_2, 0x67, 0);
        if ((rand() * 2) / 0x7fff == 0) {
            *(unsigned char *)(param_1 * 0x606 + 0x6a + DAT_00638ba8) = 0;
            *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x80;
            *(unsigned short *)(param_1 * 0x606 + 0x62 + DAT_00638ba8) =
                *(unsigned short *)(param_1 * 0x606 + 10 + DAT_00638ba8);
            (&DAT_00647460)[param_1] = ((rand() * 3) / 0x7fff) + '\n';
            FUN_005126f0(param_1, param_1, 0x67, 0);
        }
    }
}
