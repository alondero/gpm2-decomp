// MATCH: exact
// Oracle function at virtual address 0x00407300.

extern int (*DAT_006be6f4)();
extern char DAT_006e5720;
extern char DAT_006e5738;
extern char DAT_006e575c;
extern int DAT_00715078;
extern int DAT_00715088;
extern int DAT_00715090;
int FUN_00406830(int param_1, unsigned char param_2);
unsigned int FUN_00407560(unsigned int param_1, unsigned int param_2);

void FUN_00407300(void)
{
    int local_8;

    local_8 = 0;
    if ((DAT_00715090 != 9999) && (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) != 10)) {
    }
    else {
        for (; local_8 + 0 < DAT_00715088; local_8 = local_8 + 1) {
            if (FUN_00407560(*(unsigned int *)(&DAT_006e5738 + local_8 * 0x40), DAT_00715078) == 1) {
                if (((((&DAT_006e575c)[local_8 * 0x40] & 1) == 1) == 0)) {
                    if (*(int *)(&DAT_006e5720 + local_8 * 0x40) == 4) {
                        DAT_00715090 = local_8;
                        (*DAT_006be6f4)();
                        DAT_00715090 = 9999;
                        return;
                    }
                    DAT_00715090 = local_8;
                    FUN_00406830(DAT_00715090, 0x40);
                    return;
                }
            }
        skip_hit_body:
            ;
        }
    }
}
