// MATCH: exact
// Oracle function at virtual address 0x0050add0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern unsigned short DAT_0061b262;
extern char *DAT_00638ba8;
extern unsigned short DAT_00645d02;
extern unsigned short DAT_0064745c;
extern unsigned char DAT_00651240;
extern short DAT_00651b48;
extern unsigned char DAT_00661137;
extern unsigned char DAT_0066d188;
extern unsigned short DAT_0066d252;
extern unsigned char DAT_0066d268;
extern short DAT_0066d26a;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_0067d9c6;
extern int DAT_0069c994;
extern unsigned char DAT_006b4756;
int FUN_00486220();
int FUN_004877e0();
int FUN_00487f10();
int FUN_004a8f30();
int FUN_0050ac70();
int FUN_0050b040();
int FUN_0050b100();
int FUN_005191d0();
int FUN_0051f7a0();
int FUN_00522300();

void FUN_0050add0(int param_1)
{
    int local_4;

    FUN_0050ac70();
    DAT_00651b48 = 0;
    FUN_0050b040(0);
    DAT_0066e508 = 0;
    DAT_0066d252 = ((DAT_0066e508 & 8) != 0 || DAT_0066dc37 != 5) ? 3 : DAT_0066d188;
    if (param_1 != 0 && DAT_0066dc37 >= 4) {
        DAT_00661137 = 1;
    }
    if (DAT_0057b2ee != 0) {
    } else {
        FUN_00522300(param_1);
    }
    DAT_00651240 = 0;
    if (DAT_0066dc37 == 4) {
        DAT_0066d252 = 1;
    }
    if (DAT_0066dc37 != 5) {
        FUN_0051f7a0();
    }
    if (DAT_0066dc37 - 1 == 2 && DAT_00651b48 == 0) {
        if (0) {
            FUN_004877e0();
            FUN_004a8f30(0);
        }
    } else if (DAT_0066dc37 == 5 || DAT_0066dc37 == 4) {
        FUN_00487f10();
    } else {
        DAT_0066d26a = 0;
    }
    if (DAT_0066dc37 == 1) {
        DAT_0067d9c6 = 0;
        DAT_0066d268 = 0;
        DAT_0064745c = 0xffff;
    }
    if (DAT_0066dc37 < 4) {
        for (local_4 = 0; local_4 < DAT_0066d26a; local_4++) {
            DAT_00638ba8[local_4 * 0x606 + 0x16] = 0;
        }
    }
    if (((DAT_006b4756 >> 2) & 1) != 0 &&
        DAT_0066dc37 == 4 &&
        DAT_0067d9c6 == 0 &&
        (((DAT_006b4756 >> 4) & 1) != 0 ||
         ((DAT_006b4756 >> 3) & 1) != 0)) {
        DAT_0066d268 = 1;
        DAT_0066dc37--;
        FUN_00486220();
        DAT_0066dc37++;
        DAT_0067d9c6 = 1;
        DAT_00645d02 = 0;
        DAT_0069c994 = 0xc;
        DAT_00651240 = 1;
        DAT_0061b262 = 4;
        FUN_005191d0();
    } else {
        FUN_00486220();
        FUN_0050b100();
    }
}
