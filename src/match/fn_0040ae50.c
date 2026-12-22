// MATCH: exact
// Oracle function at virtual address 0x0040ae50.

extern unsigned char DAT_00713d50;
extern unsigned char DAT_00713d54;
extern unsigned char DAT_00713d58;
extern unsigned char DAT_00713d5c;
extern unsigned int DAT_00715404;
int FUN_0040afc0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int refresh_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040ae50(int param_1)
{
    if ((param_1 != 9999) && (DAT_00715404 != param_1)) {
        if (DAT_00715404 != 9999) {
            FUN_0040afc0(*(int *)(&DAT_00713d50 + DAT_00715404 * 0x14) + 1,
                *(unsigned int *)(&DAT_00713d54 + DAT_00715404 * 0x14),
                *(int *)(&DAT_00713d58 + DAT_00715404 * 0x14) - 1,
                *(unsigned int *)(&DAT_00713d5c + DAT_00715404 * 0x14));
            refresh_area(*(int *)(&DAT_00713d50 + DAT_00715404 * 0x14) + 1,
                *(unsigned int *)(&DAT_00713d54 + DAT_00715404 * 0x14),
                *(int *)(&DAT_00713d58 + DAT_00715404 * 0x14) - 1,
                *(unsigned int *)(&DAT_00713d5c + DAT_00715404 * 0x14));
        }
        if (param_1 < 0xf) {
            DAT_00715404 = param_1;
            FUN_0040afc0(*(int *)(&DAT_00713d50 + param_1 * 0x14) + 1,
                *(unsigned int *)(&DAT_00713d54 + param_1 * 0x14),
                *(int *)(&DAT_00713d58 + param_1 * 0x14) - 1,
                *(unsigned int *)(&DAT_00713d5c + param_1 * 0x14));
            refresh_area(*(int *)(&DAT_00713d50 + param_1 * 0x14) + 1,
                *(unsigned int *)(&DAT_00713d54 + param_1 * 0x14),
                *(int *)(&DAT_00713d58 + param_1 * 0x14) - 1,
                *(unsigned int *)(&DAT_00713d5c + param_1 * 0x14));
        }
    }
}
