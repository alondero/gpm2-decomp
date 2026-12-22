// MATCH: exact
// Oracle function at virtual address 0x00509370.

extern char *DAT_0055dba8;
extern unsigned char DAT_0057b2fe;

void FUN_00509370(char kind)
{
    *DAT_0055dba8 = kind;
    DAT_0055dba8++;
    DAT_0057b2fe++;
}
