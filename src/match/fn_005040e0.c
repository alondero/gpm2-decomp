// MATCH: exact
// Oracle function at virtual address 0x005040e0. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int (*DAT_0057b2f6)(char *,int);
void FUN_00504130();

void FUN_005040e0()
{
    char aa[20];

    if (DAT_0057b2ee != 0) {
        if (DAT_0057b2e6 == 0) {
            *(int *)(aa + 2) = 0x4f;
            *(int *)(aa + 10) = 0;
            DAT_0057b2f6(aa,0);
        } else {
            FUN_00504130();
        }
    }
}
