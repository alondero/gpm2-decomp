// MATCH: exact
// Oracle function at virtual address 0x004498b0.

extern char DAT_0069c860;
extern int DAT_0069c998;
extern char DAT_006adb20;
extern int DAT_006be734;
extern int DAT_00713cf0;
extern int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
unsigned char * FUN_004087b0(int param_1);
int FUN_0043cf50(void);
int FUN_0043e580(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int memcpy();
int strcpy();

void FUN_004498b0(void)
{
    int iVar1;

    iVar1 = DAT_006be734 - 0x5f >> 4;
    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(4);
        FUN_0043cf50();
        break;
    default:
        if (iVar1 < 0xd) {
            DAT_0069c998 = FUN_004417d0(iVar1, DAT_00715090 - 1);
            if (DAT_0069c998 != 0) {
                DAT_0069c998--;
                memcpy(DAT_00713cf0, &DAT_006adb20 + DAT_0069c998 * 0xae, 0xae);
                strcpy(&DAT_0069c860, (char *)FUN_004087b0(DAT_0069c998));
                FUN_00406e20(4);
                FUN_0043e580();
            }
        }
        break;
    }
}
