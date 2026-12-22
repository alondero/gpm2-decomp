// MATCH: exact
// Oracle function at virtual address 0x0040b310.

extern char DAT_005c80e0;
extern short DAT_00645d02;
extern int DAT_006dc704;
extern short player_team;
extern int DAT_006e8ed0;
extern int active_control;
extern int _DAT_00693210;
extern int _DAT_00693214;
int FUN_00409dc0(char param_1);
int FUN_0040b450(char param_1, unsigned char param_2);
int FUN_0040bbf0(void);
int FUN_00448530(void);
int FUN_0044a170(int param_1, unsigned char param_2, unsigned int param_3);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450ad0(void);
int FUN_00451200(int param_1);
int FUN_004e78e0(unsigned int param_1);

void FUN_0040b310(void)
{
    DAT_006dc704 = DAT_006e8ed0;
    switch(active_control) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
    case 0xb:
        FUN_0044a170(active_control, active_control - 1, FUN_0040b450);
        break;
    case 6:
        DAT_00645d02 = 0;
        FUN_004e78e0(0);
        break;
    case 7:
        FUN_00451200(0x1c);
        break;
    case 9:
        FUN_00451200(0x20);
        break;
    case 0xc:
        FUN_0040bbf0();
        FUN_00448530();
        if (*(short *)(&DAT_005c80e0 + player_team * 2) != 0) {
            _DAT_00693210 = 0xfffffffd;
            _DAT_00693214 = 0xfffffffc;
        }
        else {
            _DAT_00693210 = 0xffffffff;
            _DAT_00693214 = 0xfffffffe;
        }
        FUN_0044ead0(0);
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
