// MATCH: exact
// Oracle function at virtual address 0x004a8ce0.

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069f2a1;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004488d0(void);
int FUN_004a3d80(void);
int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3);
int FUN_004c3c10(void);
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);
int FUN_004c3dc0(void);

void FUN_004a8ce0(int param_1)
{
    struct {
        int part;
        int offer;
        int result;
    } f;

    f.result = 1;
    f.offer = 0;
    FUN_004c3c10();
    if ((unsigned int)(unsigned char)(&DAT_0069f2a1)[param_1 * 0xe78] == 0) {
        for (f.part = 0; f.part < 3; f.part = f.part + 1) {
            if (FUN_004a8dd0(param_1, f.part, (unsigned int *)&f.offer) == 0) {
                if (FUN_004417d0(param_1, f.part) != 0) {
                    FUN_004c3c40(10, param_1, 2, 10, f.part, f.offer, 0xffffffff);
                    f.result = 0;
                }
            }
        }
    }
    if (f.result != 0) {
        FUN_004488d0();
        DAT_0069c994 = 0;
        FUN_004a3d80();
    }
    else {
        FUN_004c3dc0();
    }
}
