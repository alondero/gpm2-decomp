// MATCH: exact
// Oracle function at virtual address 0x00469d60.

extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned int active_control;
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
int FUN_004158a0(void);
int FUN_00450ad0(void);
int FUN_00469e30(void);
int FUN_004d0100(void);

void FUN_00469d60(void)
{
    switch(active_control) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_0040b0a0();
        break;
    case 2:
        FUN_004d0100();
        break;
    case 3:
    case 4:
    case 5:
        DAT_0069c998 = active_control - 3;
        DAT_0069c99c = DAT_0069c998;
        FUN_004158a0();
        break;
    case 6:
    case 7:
    case 8:
        DAT_0069c998 = active_control - 6;
        DAT_0069c99c = DAT_0069c998;
        FUN_00469e30();
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
