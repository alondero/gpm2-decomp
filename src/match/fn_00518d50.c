// MATCH: exact
// Oracle function at virtual address 0x00518d50. Workflow: docs/MATCHING.md

extern unsigned char DAT_006b3d28;
extern short DAT_0066d250;
extern short DAT_006dc7e0;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern short DAT_00645d02;
extern unsigned char DAT_0069f966[];
extern unsigned char DAT_0069ec0c[];
extern unsigned char DAT_0069ec0d[];
extern unsigned char DAT_0069ec0e[];
void FUN_004a7780();
void FUN_0051fad0();
void FUN_00480000();
int FUN_004f9db0();
void FUN_004a3cf0();
void FUN_004a3d20();
void FUN_0040b0a0();
void FUN_0046ef50();
void FUN_00465780();

#pragma pack(push,1)
struct copy_record {
    char data[148];
};
#pragma pack(pop)

extern struct copy_record DAT_0066d110;
extern struct copy_record DAT_006ac440;

void FUN_00518d50(int param_1,int param_2)
{
    int pp;

    pp = 0;
    if (param_1 != 0) {
        DAT_006b3d28 = 1;
        DAT_0066d250 = param_2;
        FUN_004a7780();
        FUN_0051fad0();
        FUN_00480000(2);
        DAT_0069c994 = DAT_006dc7e0;
        DAT_0069c998 = FUN_004f9db0(2);
        if (DAT_0069c998 == -1) {
            FUN_004a3cf0();
            FUN_004a3d20();
            FUN_0040b0a0();
            return;
        }
        DAT_006ac440 = DAT_0066d110;
        *(short *)(DAT_0069f966 + DAT_006dc7e0 * 3704) = 0;
        DAT_0069ec0c[DAT_006dc7e0 * 3704] = 0;
        DAT_0069ec0d[DAT_006dc7e0 * 3704] = 3;
        DAT_0069ec0e[DAT_006dc7e0 * 3704]++;
        FUN_0046ef50(DAT_006dc7e0,param_2);
        DAT_00645d02 = 7;
        FUN_00465780(4);
    } else {
        FUN_0040b0a0();
    }
}
