// MATCH: exact
// Oracle function at virtual address 0x0040fbc0.

extern unsigned char cheats_on;
extern char panel_text;
extern char s_Cheat_Mode__Off_00715a54[];
extern char s_Cheat_Mode__On_00715a44[];
int strcpy();

void set_cheat_mode_label(void)
{
    if (cheats_on != 0) {
        strcpy(&panel_text + 0x1f4, s_Cheat_Mode__On_00715a44);
    }
    else {
        strcpy(&panel_text + 0x1f4, s_Cheat_Mode__Off_00715a54);
    }
}
