// MATCH: exact
// Oracle function at virtual address 0x005025b0. Workflow: docs/MATCHING.md

extern int DAT_0056c6b0;
extern int DAT_0056c6c0;
extern int DAT_0056c6c8[];
extern int DAT_0056c6cc;
extern int DAT_0056c6d0[];
extern int DAT_0056c6e4[];
extern int DAT_006dc7e0;
void FUN_00502670();
int FUN_00506c40();

void FUN_005025b0()
{
    int pp;

    pp = 0;
    if (DAT_0056c6c8[0] == 0 && DAT_0056c6cc == 0) {
        return;
    }
    while (DAT_0056c6c8[0] > DAT_0056c6cc) {
            DAT_0056c6cc++;
            DAT_0056c6e4[pp * 6] = 1;
            if (DAT_0056c6c0 == 0x75) {
                DAT_0056c6d0[pp * 6] = 0;
            } else {
                DAT_0056c6d0[pp * 6] = 1;
            }
            FUN_00502670(&DAT_0056c6b0);
            pp++;
    }
    FUN_00506c40(0x78,0,0xfe,0,&DAT_006dc7e0,2);
}
