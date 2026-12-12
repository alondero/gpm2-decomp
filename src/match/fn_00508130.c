// MATCH: exact
// Oracle function at virtual address 0x00508130. Workflow: docs/MATCHING.md

extern int DAT_0057b2ca;

int FUN_00508130(int param_1,int param_2,int param_3)
{
    int pp;
    int mm;
    pp = DAT_0057b2ca;
    if (pp == 0) {
        return 0;
    }
    (*(int (__fastcall **)(int,int,int))(*(int *)(pp + 0x866) + 0x5c))(*(int *)(pp + 0x866),param_2,param_3);
    mm = *(int *)(*(int *)(pp + 0x866) + 0x18);
    if (*(int *)(*(int *)(pp + 0x866) + 0xc) < 0) {
        mm = mm * -1;
    }
    return mm;
}
