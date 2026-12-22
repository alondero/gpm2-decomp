// MATCH: exact
// Oracle function at virtual address 0x0046f4f0.

extern unsigned int DAT_0068039c;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dd500;
extern unsigned char DAT_006e5720;
extern unsigned char DAT_006e573c;
extern unsigned char DAT_006e5740;
extern unsigned char DAT_006e5744;
extern unsigned int DAT_00715088;
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0046f310(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6,
    char *param_7, unsigned int param_8)
{
    FUN_00406630(0, param_1, param_2, param_3 - param_1, param_4 - param_2);
    strcpy(&DAT_006dd500 + (DAT_00715088 - 1) * 50, param_7);
    *(unsigned int *)(&DAT_006e5720 + (DAT_00715088 - 1) * 0x40) = 3;
    *(unsigned int *)(&DAT_006e573c + (DAT_00715088 - 1) * 0x40) = param_6;
    *(unsigned int *)(&DAT_006e5740 + (DAT_00715088 - 1) * 0x40) = param_8;
    if (param_5 == 0) {
        *(int *)(&DAT_006e5744 + (DAT_00715088 - 1) * 0x40) = param_2 + 1;
    }
    else {
        *(int *)(&DAT_006e5744 + (DAT_00715088 - 1) * 0x40) = param_5;
    }
    *(int *)(&DAT_006e5744 + (DAT_00715088 - 1) * 0x40) =
        *(int *)(&DAT_006e5744 + (DAT_00715088 - 1) * 0x40) + DAT_006be744;
    FUN_0046f310(DAT_00715088 - 1, param_6, param_7, param_8);
    DAT_0068039c = 0;
}
