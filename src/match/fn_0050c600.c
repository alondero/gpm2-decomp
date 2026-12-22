// MATCH: exact
// Oracle function at virtual address 0x0050c600.

typedef int code();

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00651596;
extern short DAT_00651b0c;
extern char DAT_0066d3b6;
extern short DAT_0066d40a;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2a;
extern unsigned char DAT_0069eb3b;
int FUN_00407550(void);
int FUN_004112e0(void);
unsigned int FUN_00487130(void);
int FUN_004875c0(void);
int FUN_00489aa0(unsigned int param_1, int param_2);
int FUN_00489dd0(unsigned int param_1, int param_2);
int FUN_004a2100(code *param_1);
int FUN_004a8f30(int param_1);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_0050c940(int param_1, short param_2);
int FUN_0050ca80();

void FUN_0050c600(void)
{
    unsigned int local_10;
    unsigned int local_c;
    int local_8;

    DAT_0066d40a = 0;
    DAT_0067db2a = 1;
    if (FUN_004112e0() != 0) {
        FUN_004a2100(FUN_00407550);
    }
    DAT_00651596 = 0x23;
    DAT_00651b0c = DAT_00651596;
    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        if (((&DAT_0069eb3b)[*(short *)(local_8 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) &&
            (*(short *)(local_8 * 0x606 + 0x4f4 + DAT_00638ba8) == 9999) &&
            (*(unsigned char *)(local_8 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
            if (!((*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 0x87) &&
                (*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 0x82) &&
                (*(unsigned char *)(local_8 * 0x606 + 0x21 + DAT_00638ba8) < *(unsigned char *)(local_8 * 0x606 + 0x20 + DAT_00638ba8)))) {
            }
            else {
                if (!((*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 8) &&
                    (*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 0x85))) {
                }
                else {
                    if (!(DAT_0066d3b6 < 2)) {
                        FUN_0050ca80(local_8, FUN_00487130(), 0);
                    }
                    if (*(char *)(local_8 * 0x606 + 0x7e + DAT_00638ba8) < 5) {
                        *(unsigned char *)(local_8 * 0x606 + 0x7e + DAT_00638ba8) = 5;
                    }
                    FUN_00489aa0(*(unsigned char *)(local_8 * 0x606 + 0x26 + DAT_00638ba8),
                        (int)*(short *)(local_8 * 0x606 + 0x24 + DAT_00638ba8));
                    FUN_00489dd0(*(unsigned char *)(local_8 * 0x606 + 0x26 + DAT_00638ba8),
                        (int)*(short *)(local_8 * 0x606 + 0x24 + DAT_00638ba8));
                    FUN_0050c940(local_8, local_8 * 6 + 0x14);
                }
            }
        }
    }
    FUN_004a8f30(1);
    FUN_004875c0();
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0066e508 & 8) == 0)) {
        local_10 = 8;
        local_c = 0;
        FUN_00506c40(0x1d, 0, 0xfd, 0, &local_10, 8);
    }
}
