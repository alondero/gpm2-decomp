// MATCH: exact
// Oracle function at virtual address 0x0044fce0.

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern char DAT_00692fac;
extern int DAT_0071760c;
char FUN_00403630(unsigned int param_1, int param_2, unsigned int param_3, int param_4);

int FUN_0044fce0(void)
{
    int index;

    for (index = 0; DAT_0071760c > (index + 0); index = index + 1) {
        if (((((&DAT_00692fac)[index * 0x40] & 1) == 1) == 0)) {
            if (FUN_00403630(*(unsigned int *)(&DAT_00692f74 + index * 0x40),
                *(unsigned int *)(&DAT_00692f78 + index * 0x40),
                *(unsigned int *)(&DAT_00692f7c + index * 0x40),
                *(unsigned int *)(&DAT_00692f80 + index * 0x40)) == 1) {
                return index;
            }
        }
    skip_control_body:
        ;
    }
    return 9999;
}
