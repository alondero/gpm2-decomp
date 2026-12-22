// MATCH: exact
// Oracle function at virtual address 0x0045c000.

extern short DAT_00645d02;
extern unsigned char DAT_006515ba;
extern unsigned char session_type;

unsigned int FUN_0045c000(unsigned int param_1, int param_2)
{
    if ((session_type != 0) && (DAT_00645d02 == 5)) {
        if (param_2 <= *(short *)(&DAT_006515ba + param_1 * 0x62)) {
            *(short *)(&DAT_006515ba + param_1 * 0x62) =
                *(short *)(&DAT_006515ba + param_1 * 0x62) - param_2;
        }
        else {
            return 0;
        }
    }
    return 1;
}
