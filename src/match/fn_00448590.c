// MATCH: exact
// Oracle function at virtual address 0x00448590.

extern unsigned char DAT_0069c900;
extern unsigned char DAT_006ba645;
extern unsigned char DAT_006e8ef0;
extern unsigned char DAT_0071625a;
int FUN_00406e20(unsigned char param_1);
int FUN_0040bbf0(void);
int FUN_00448630(unsigned int param_1);
int FUN_00448800(int param_1, int param_2);
int FUN_004488d0(void);

void FUN_00448590(void)
{
    ++DAT_0069c900;
    if ((int)(unsigned int)DAT_0069c900 < (int)(char)DAT_0071625a) {
        FUN_00448800(0, 1);
    }
    else {
        FUN_004488d0();
        FUN_0040bbf0();
        if ((int)(char)DAT_006e8ef0 == 10) {
            FUN_00406e20(4);
        }
        FUN_00448800(0, 1);
        if ((unsigned int)(unsigned char)DAT_006ba645 != 0) {
            FUN_00448630(3);
        }
        else {
            FUN_00448630(0);
        }
    }
}
