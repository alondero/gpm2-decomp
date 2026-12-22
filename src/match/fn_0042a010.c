// MATCH: exact
// Oracle function at virtual address 0x0042a010.

extern char DAT_0069eb30;
extern char DAT_0069eef5;
extern short DAT_006dc7e0;
extern char DAT_006e9328;
extern int DAT_00715ca4;
extern char s_Malcolm_Dugdale_00715f54[];
int FUN_00424860(void);
int strcpy();

void FUN_0042a010(void)
{
    strcpy((char *)((&DAT_0069eb30 + DAT_006dc7e0 * 0xe78) + 0x3c6), s_Malcolm_Dugdale_00715f54);
    (&DAT_0069eef5)[DAT_006dc7e0 * 0xe78] = 0;
    DAT_006e9328 = 4;
    DAT_00715ca4 = 0;
    FUN_00424860();
}
