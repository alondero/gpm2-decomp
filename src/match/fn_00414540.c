// MATCH: exact
// Oracle function at virtual address 0x00414540.

extern int DAT_00713cf0;
int FUN_00414580();
int load_file_block();

void FUN_00414540(int param_1)
{
    int aa;

    aa = FUN_00414580(param_1);
    load_file_block("helm1.edy", DAT_00713cf0, 0x1000, aa);
}
