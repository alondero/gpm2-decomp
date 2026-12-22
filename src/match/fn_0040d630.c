// MATCH: exact
// Oracle function at virtual address 0x0040d630.

extern short DAT_006dc7e0;
extern unsigned char DAT_007153fc;
int FUN_00407bb0(unsigned int param_1, unsigned char param_2);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_0040d630(unsigned int param_1)
{
    if ((unsigned char)DAT_007153fc != 0) {
        FUN_0049d850(500, 0, 0x8b, 0x14);
        if (param_1 != 0) {
            FUN_00407bb0((int)DAT_006dc7e0, 0);
        }
        else {
            FUN_00407bb0((int)DAT_006dc7e0, 4);
        }
    }
}
