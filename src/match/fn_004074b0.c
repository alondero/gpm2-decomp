// MATCH: exact
// Oracle function at virtual address 0x004074b0.

extern int DAT_006e5724;
extern int DAT_006e5728;
extern int DAT_006e572c;
extern char DAT_006e5730;
extern char DAT_006e575c;
extern int DAT_00715088;
char FUN_00403630(unsigned int param_1, int param_2, unsigned int param_3, int param_4);

int FUN_004074b0(void)
{
    int index;

    for (index = 0; DAT_00715088 > (index + 0); index = index + 1) {
        if (FUN_00403630((&DAT_006e5724)[index * 0x10], (&DAT_006e5728)[index * 0x10],
            (&DAT_006e572c)[index * 0x10],
            *(unsigned int *)(&DAT_006e5730 + index * 0x40)) == 1) {
            if (((((&DAT_006e575c)[index * 0x40] & 1) == 1) == 0)) {
                return index;
            }
        }
    skip_hit_body:
        ;
    }
    return 9999;
}
