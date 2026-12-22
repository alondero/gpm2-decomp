// MATCH: exact
// Oracle function at virtual address 0x004d6460.

extern unsigned char DAT_005c94a0;
extern unsigned char DAT_005c94a4;
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_004d6460(int param_1, int param_2)
{
    restore_area(*(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
        *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10);
    if (param_2 != 0) {
        show_area(*(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
            *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10);
    }
}
