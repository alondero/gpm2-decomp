// MATCH: exact
// Oracle function at virtual address 0x00426a70.

extern unsigned char DAT_005ca094;
extern char DAT_005ca188;
extern short DAT_00645d02;
extern char DAT_0069ced4;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern char DAT_0069f136;
extern char DAT_006b4794;
extern char DAT_006b47f4;
extern char DAT_006b47f6;
extern int DAT_006b7420;
extern int DAT_006b7584;
extern short DAT_006dc7e0;
extern char DAT_00715f80;
extern int DAT_00717610;
int FUN_00413200(void);
int FUN_00415ee0(void);
int FUN_0041b090(void);
unsigned char * FUN_0045b630(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004c3df0(void);
unsigned char * FUN_004c9950(int param_1, int param_2);
int FUN_004cf8e0(void);

void FUN_00426a70(void)
{
    int local_10;
    int local_c;
    int local_8;

    if (DAT_00717610 == 0) {
        return;
    }
    switch(DAT_006b7584) {
    case 10:
        if (DAT_00717610 == 2) {
            *(unsigned short *)
                (&DAT_006b4794 +
                DAT_006dc7e0 * 0x1b0 + *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) * 0x90) =
                *(unsigned short *)
                (&DAT_006b4794 +
                DAT_006dc7e0 * 0x1b0 + *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) * 0x90) &
                ~DAT_0069cefc;
            for (local_10 = 0; local_10 < 0x13; local_10 = local_10 + 1) {
                FUN_0045b630((int)DAT_006dc7e0, *(unsigned int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c),
                    local_10, 0, &local_8);
                if ((unsigned char)(&DAT_00715f80)[local_10] - 1 == local_8) {
                    local_8 = FUN_004c9950((int)DAT_006dc7e0, local_10);
                }
                if (*(char *)((int)&DAT_0069ced4 + local_10) < local_8) {
                    local_c = FUN_004c9950((int)DAT_006dc7e0, local_10);
                    if (*(char *)((int)&DAT_0069ced4 + local_10) < local_c) {
                        local_c = (int)*(char *)((int)&DAT_0069ced4 + local_10);
                    }
                    *(int *)(&DAT_0069f136 + DAT_006dc7e0 * 0xe78) =
                        *(int *)(&DAT_0069f136 + DAT_006dc7e0 * 0xe78) + 10;
                    FUN_0045bae0((int)DAT_006dc7e0,
                        *(unsigned int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c), local_10, local_c
                        , 0);
                }
            }
            if (*(short *)(&DAT_006b47f4 +
                DAT_006dc7e0 * 0x1b0 +
                *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) * 0x90) < DAT_0069cefa) {
                *(short *)(&DAT_006b47f6 +
                    DAT_006dc7e0 * 0x1b0 +
                    *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) * 0x90) =
                    (DAT_0069cefa -
                    *(short *)(&DAT_006b47f4 +
                    DAT_006dc7e0 * 0x1b0 +
                    *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) * 0x90)) +
                    *(short *)(&DAT_006b47f6 +
                    DAT_006dc7e0 * 0x1b0 +
                    *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) * 0x90);
            }
        }
        FUN_004c3df0();
        return;
    case 0x49:
    case 0x4a:
        FUN_00413200();
        return;
    case 0x4c:
        FUN_00413200();
        FUN_00415ee0();
        return;
    }

    if (DAT_00645d02 == 10) {
        FUN_004cf8e0();
    }
    else {
        switch(DAT_006b7420) {
        case 8:
            FUN_00413200();
            break;
        case 10:
            FUN_004c3df0();
            break;
        default:
            FUN_0041b090();
            break;
        }
    }
}
