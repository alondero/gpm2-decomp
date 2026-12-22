// MATCH: exact
// Oracle function at virtual address 0x0045c000.

extern short page_context;
extern unsigned char DAT_006515ba;
extern unsigned char session_type;

unsigned int FUN_0045c000(unsigned int team, int work)
{
    if ((session_type != 0) && (page_context == 5)) {
        if (work <= *(short *)(&DAT_006515ba + team * 0x62)) {
            *(short *)(&DAT_006515ba + team * 0x62) =
                *(short *)(&DAT_006515ba + team * 0x62) - work;
        }
        else {
            return 0;
        }
    }
    return 1;
}
