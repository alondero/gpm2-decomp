// MATCH: exact
// Oracle function at virtual address 0x00446e70.

extern int DAT_0069c994;
extern char DAT_0069f2a4;
extern int DAT_006be744;
extern int DAT_006e8eec;
extern int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
int FUN_0040b0a0(void);
int FUN_0043b8a0(void);
int FUN_0043c3a0(void);
int FUN_00446ac0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_00446d90(int param_1);

void FUN_00446e70(void)
{
    int old;

    switch (DAT_00715090) {
    case 0:
        DAT_0069f2a4 = (char)(DAT_0069c994 + 1);
        FUN_00406e20(4);
        FUN_0043c3a0();
        FUN_0040b0a0();
        break;
    case 1:
        FUN_00406e20(4);
        FUN_0043b8a0();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if (DAT_00715090 - 2 != DAT_0069c994) {
            old = DAT_0069c994;
            DAT_0069c994 = DAT_00715090 - 2;
            FUN_00446ac0(DAT_006e8eec + 0x14, old * 0x23 + DAT_006be744 + 0x37, 3, 0, 1, old, 1);
            FUN_00446ac0(DAT_006e8eec + 0x14, DAT_0069c994 * 0x23 + DAT_006be744 + 0x37, 3, 1, 1, DAT_0069c994,
                1);
            FUN_00446d90(1);
        }
        break;
    case 7:
        DAT_00715090 = DAT_0069c994 + 2;
        DAT_00715090++;
        if (6 < DAT_00715090) {
            DAT_00715090 = 2;
        }
        FUN_00446e70();
        break;
    }
}
