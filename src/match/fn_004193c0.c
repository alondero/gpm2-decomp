// MATCH: exact
// Oracle function at virtual address 0x004193c0.

extern char DAT_00692f9c;
extern int DAT_0069c99c;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00406e20(unsigned char param_1);
int FUN_00417370(unsigned char param_1);
int FUN_004174c0(unsigned char param_1);

void FUN_004193c0(void)
{
    switch (DAT_00715090) {
    default:
        if (DAT_006e8ef0 == 10) {
            DAT_0069c99c = *(unsigned int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            DAT_0069c99c = *(unsigned int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
    case 0:
        FUN_00406e20(0);
        FUN_00417370(0);
        FUN_004174c0(0);
        break;
    }
}
