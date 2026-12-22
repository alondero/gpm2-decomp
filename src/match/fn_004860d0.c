// MATCH: exact
// Oracle function at virtual address 0x004860d0.

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern short DAT_006dc7e0;
extern int DAT_00717610;
extern char s_dumgame_pcx_00718890[];
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_00453c40(void);
int FUN_00457140(void);
int FUN_00458c60(void);

void FUN_004860d0(void)
{
    FUN_00411d80(s_dumgame_pcx_00718890, 0x104);
    DAT_0069c994 = (int)(short)DAT_006dc7e0;
    switch(*(int *)(&DAT_00692f9c + DAT_00717610 * 0x40)) {
    case 0x20:
        FUN_00453c40();
        break;
    case 0x21:
        FUN_00457140();
        break;
    case 0x22:
        FUN_00458c60();
        break;
    default:
        ;
    }
}
