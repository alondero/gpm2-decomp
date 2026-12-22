// MATCH: exact
// Oracle function at virtual address 0x0040e390.

extern unsigned int DAT_005caf60;
extern unsigned char DAT_0061b23c;
extern unsigned char DAT_0061b250;
extern unsigned char DAT_0061b258;
extern unsigned short DAT_006b4754;
extern int DAT_006ba640;
extern unsigned int panel_control;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_00406e20(unsigned char param_1);
int FUN_00472f60(int param_1, int param_2);
int FUN_00473090(int param_1, int param_2, int param_3, int param_4);
int FUN_00481050(void);
int FUN_004b38b0(void);
int FUN_004b3bb0(void);
int FUN_00523390(void);
int FUN_005270a0(void);

void FUN_0040e390(void)
{
    switch(panel_control) {
    case 0:
        DAT_005caf60 = 0;
        if ((DAT_006b4754 & 1) != 0) {
            if (DAT_006ba640 != 0) {
                FUN_00481050();
            }
            else {
                FUN_004b3bb0();
            }
        }
        else {
            DAT_005caf60 = 0xffffffff;
            (*(unsigned char *)((char *)&DAT_0061b23c + 0)) = 1;
            (*(unsigned char *)((char *)&DAT_0061b250 + 0)) = 0;
            (*(unsigned char *)((char *)&DAT_0061b258 + 0)) = 0;
            FUN_004b38b0();
        }
        FUN_00406e20(0);
        FUN_00523390();
        FUN_005270a0();
        break;
    case 1:
        if ((DAT_006b4754 & 1) != 0) {
            DAT_006b4754 = DAT_006b4754 & 0xfffe;
        }
        else {
            DAT_006b4754 = DAT_006b4754 | 1;
        }
        FUN_00472f60(panel_control, 2);
        FUN_00406830(panel_control, 0);
        break;
    case 2:
        if ((DAT_006b4754 & 2) != 0) {
            DAT_006b4754 = DAT_006b4754 & 0xfffd;
        }
        else {
            DAT_006b4754 = DAT_006b4754 | 2;
        }
        FUN_00473090(2, 2, (DAT_006b4754 & 2) >> 1, 2);
        FUN_00406830(2, 0);
        break;
    case 3:
        if ((DAT_006b4754 & 0x100) != 0) {
            DAT_006b4754 = DAT_006b4754 & 0xfeff;
        }
        else {
            DAT_006b4754 = DAT_006b4754 | 0x100;
        }
        FUN_00473090(3, 3, (DAT_006b4754 & 0x100) >> 8, 2);
        FUN_00406830(3, 0);
        break;
    }
}
