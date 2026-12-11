// MATCH: exact
// Oracle function at virtual address 0x00414540. Workflow: docs/MATCHING.md

extern int DAT_00713cf0;
int FUN_00414580();
int FUN_00403460();

void FUN_00414540(int param_1)
{
    int aa;

    aa = FUN_00414580(param_1);
    FUN_00403460("helm1.edy", DAT_00713cf0, 0x1000, aa);
}
