// MATCH: exact
// Oracle function at virtual address 0x0040b450.

extern short DAT_00645d02;
extern unsigned int DAT_0067dc3c;
extern unsigned char season_number;
int FUN_00412a50(unsigned int param_1);
int FUN_00453970(unsigned int param_1);
int FUN_004707e0(int param_1);
int FUN_00475820(int param_1);
int FUN_0047f430(unsigned int param_1);
int FUN_004c0ca0(void);
int FUN_004d71d0(unsigned int param_1);
int FUN_004e8470(unsigned int param_1);
int FUN_004ef360(unsigned int param_1);

void FUN_0040b450(char param_1, unsigned char param_2)
{
    if (param_1 != -1) {
        switch(param_2) {
        case 0:
            FUN_00453970((int)param_1);
            break;
        case 1:
            if (season_number > 0) {
                FUN_004c0ca0();
            }
            FUN_00412a50((int)param_1);
            break;
        case 2:
            DAT_00645d02 = 0;
            FUN_004e8470((int)param_1);
            break;
        case 3:
            FUN_00475820((int)param_1);
            break;
        case 4:
            DAT_0067dc3c = 0;
            FUN_0047f430((int)param_1);
            break;
        case 7:
            DAT_00645d02 = 0;
            FUN_004707e0((int)param_1);
            break;
        case 9:
            DAT_00645d02 = 0;
            FUN_004d71d0((int)param_1);
            break;
        case 10:
            DAT_00645d02 = 0;
            FUN_004ef360((int)param_1);
            break;
        }
    }
}
