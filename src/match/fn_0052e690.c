// MATCH: exact
// Oracle function at virtual address 0x0052e690.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern unsigned char DAT_0064604f;
extern short DAT_0066d3bc;
extern unsigned char DAT_0066dc37;
extern char DAT_0067d9d0[];
extern short DAT_0067d9d6;
extern short DAT_0067da2c;
extern short DAT_0067da2e;
extern short DAT_0067da30;
extern short DAT_0067da32;
extern short DAT_0067da34;
extern char DAT_0069eb3b[];
extern int FUN_0052c5d0();
extern int FUN_0052e2d0();
extern int FUN_00532960();
extern int memcpy();

void FUN_0052e690(int param_1, int param_2, int param_3)
{
    int local_4;

    if (DAT_0066dc37 != 5) {
    }
    else {
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0 && DAT_0064604f != 0) {
            FUN_00532960(0, param_1, 0x6f, param_2, param_3);
            if (param_2 < 0) {
            }
            else {
                local_4 = 1;
                if (*(short *)(param_2 * 0x606 + DAT_00638ba8 + 0xc) == 0) {
                    local_4 = 1;
                }
                else {
                    if (DAT_0057b2ee == 0x63 || DAT_0057b2ee == 1) {
                        if (*(unsigned char *)(DAT_0069eb3b + *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 1 || (param_3 != -1 && *(unsigned char *)(DAT_0069eb3b + *(short *)(param_3 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 1)) {
                            local_4 = 1;
                        }
                        else {
                            local_4 = 0;
                        }
                    }
                }
                if (local_4 != 0) {
                    FUN_0052e2d0();
                }
            }
        }
        if (DAT_0067d9d6 == 0) {
        }
        else {
            if (DAT_0067da2c >= 0x13) {
                DAT_0067da2c--;
            }
            for (local_4 = DAT_0067da2c; local_4 >= 0; local_4--) {
                memcpy((int)(DAT_0067d9d0 + (local_4 + 1) * 0xa + 0x5e), (int)(DAT_0067d9d0 + local_4 * 0xa + 0x5e), 0xa);
            }
            DAT_0067da2e = param_1;
            DAT_0067da30 = param_2;
            DAT_0067da32 = param_3;
            DAT_0067da34 = DAT_0066d3bc;
            DAT_0067da2c++;
            if (param_1 <= 2 && param_2 > 2 && *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0xc) != 0) {
            }
            switch (param_1) {
                break;
            default:
                break;
            }
            FUN_0052c5d0(0xffff, 1);
        }
    }
}
