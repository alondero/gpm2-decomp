// MATCH: exact
// Oracle function at virtual address 0x0050c410.

extern unsigned int DAT_00638ba8;
extern short DAT_0066d26a;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_0069eb3b;
unsigned int FUN_00487130(void);
int FUN_0050c5f0(void);
int FUN_0050ca80(int param_1, int param_2, int param_3);

void FUN_0050c410(void)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int uVar1;
    } f;

    f.local_c = 0;
    if (DAT_0066dc37 == '') {
        FUN_0050c5f0();
    }
    else if (DAT_0066dc37 != '') {
        for (f.local_c = 0; f.local_c < (DAT_0066d26a+0); f.local_c = f.local_c + 1) {
            if ((*(unsigned char *)(f.local_c * 0x606 + 0x514 + DAT_00638ba8) < 8) &&
                ((&DAT_0069eb3b)[*(short *)(f.local_c * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '')) {
                f.local_14 = 0;
                for (f.local_10 = 0; f.local_10 < 8; f.local_10 = f.local_10 + 1) {
                    if ((*(unsigned char *)(f.local_10 * 3 + f.local_c * 0x606 + 0x517 + DAT_00638ba8) != 0) &&
                        (*(char *)(f.local_10 * 3 + f.local_c * 0x606 + 0x519 + DAT_00638ba8) < 'd')) {
                        f.local_14 = f.local_14 + 1;
                    }
                }
                if (f.local_14 < 4) {
                    f.uVar1 = *(unsigned char *)(f.local_c * 0x606 + 0x511 + DAT_00638ba8);
                    if ((FUN_00487130() != 6) && ((DAT_0066dc37 == '' || (DAT_0066dc37 == '')))) {
                        FUN_0050ca80(f.local_c, 9, 1);
                    }
                    *(unsigned char *)(f.local_c * 0x606 + 0x511 + DAT_00638ba8) = f.uVar1;
                }
            }
        }
    }
}
