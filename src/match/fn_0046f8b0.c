// MATCH: exact
// Oracle function at virtual address 0x0046f8b0.

extern int DAT_006803a0;
extern int DAT_006803a4;
extern int DAT_006803a8;
extern int DAT_006803ac;
extern int DAT_006803b0;
extern int DAT_006803b4;
extern int DAT_006803b8;
extern int DAT_006803bc;
extern int DAT_006803c4;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_006803c9;
extern unsigned char DAT_006803d0;
extern int DAT_006be730;
extern unsigned char DAT_006e89ef;
extern unsigned char DAT_006e8ef0;
int FUN_00470100(void);
int strcpy();

void FUN_0046f8b0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, char *param_7, unsigned int param_8)
{
    DAT_006803a0 = param_1;
    DAT_006803a4 = param_2;
    DAT_006803a8 = param_3;
    DAT_006803ac = param_4;
    DAT_006803b0 = DAT_006803a0 + 5;
    DAT_006803b4 = param_5;
    DAT_006803bc = param_6;
    DAT_006803c8 = 0;
    DAT_006e89ef = DAT_006e8ef0;
    DAT_006e8ef0 = 0xc;
    strcpy(&DAT_006803d0, param_7);
    DAT_006803b8 = param_7;
    DAT_006803c4 = param_8 | 0x10;
    DAT_006803c8 = 1;
    DAT_006be730 = DAT_006803a8;
    FUN_00470100();
    DAT_006803c9 = 1;
}
