// MATCH: exact
// Oracle function at virtual address 0x004abcf0.

extern int DAT_0065123c;
extern char DAT_006adb20;
extern short DAT_006b1ca2;
extern int DAT_007191ec;
int FUN_004b4010(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int rand();

void FUN_004abcf0(int param_1)
{
    if ((DAT_0065123c < param_1) && (DAT_007191ec == 0)) {
        if ((rand() * 7) / 0x7fff == 0) {
            if (DAT_0065123c == 0) {
                FUN_004b4010(0x48, 0, 2, (int)(char)(&DAT_006adb20)[DAT_006b1ca2 * 0xae], 0, 0, 0);
            }
            else {
                FUN_004b4010(0x48, 0, 4, DAT_0065123c,
                    (int)(char)(&DAT_006adb20)[(&DAT_006b1ca2)[DAT_0065123c * 0xd] * 0xae], 0, 0);
            }
            DAT_0065123c = DAT_0065123c + 1;
        }
    }
}
