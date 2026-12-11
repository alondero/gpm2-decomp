// MATCH: exact
extern int DAT_006e8ed0;
extern int DAT_006dc704;
extern unsigned char DAT_0067db2a;
extern int DAT_006f7344;
int FUN_00403340();
void FUN_00525ac0();

void FUN_0051dfa0()
{
    int pp;

    pp = 0;
    DAT_006dc704 = DAT_006e8ed0;
    DAT_0067db2a = 0;
    FUN_00403340("compicon.edy", DAT_006f7344, 0xa000);
    FUN_00525ac0();
}
