// MATCH: exact
// Oracle function at virtual address 0x004de850.

extern unsigned char DAT_005beb90;
extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
extern short DAT_00645d02;
extern unsigned int active_control;
int advance_game(char param_1);
int FUN_004d7290(void);
int FUN_004d7f60(void);
int FUN_004de6b0(int param_1);
int abs();

void FUN_004de850(void)
{
    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        *(short *)(&DAT_005beb90 + (unsigned int)DAT_005c9488 * 0x2a + (unsigned int)DAT_005c9489 * 0xb7c) =
            -abs((int)*(short *)(&DAT_005beb90 +
            (unsigned int)DAT_005c9488 * 0x2a + (unsigned int)DAT_005c9489 * 0xb7c));
        FUN_004de6b0(DAT_005c9489);
    case 2:
        if (DAT_00645d02 == 10) {
            FUN_004d7f60();
        }
        else {
            FUN_004d7290();
        }
        break;
    }
}
