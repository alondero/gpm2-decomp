// MATCH: exact
// Oracle function at virtual address 0x0040fbc0.

extern unsigned char DAT_006ba644;
extern char DAT_006dd500;
extern char s_Cheat_Mode__Off_00715a54[];
extern char s_Cheat_Mode__On_00715a44[];
int strcpy();

void FUN_0040fbc0(void)
{
    if (DAT_006ba644 != 0) {
        strcpy(&DAT_006dd500 + 0x1f4, s_Cheat_Mode__On_00715a44);
    }
    else {
        strcpy(&DAT_006dd500 + 0x1f4, s_Cheat_Mode__Off_00715a54);
    }
}
