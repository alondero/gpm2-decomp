// MATCH: exact
// Oracle function at virtual address 0x005092d0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0054e7fa;
extern int DAT_0057b3cc;
extern unsigned char DAT_0066d254;
char FUN_00508490(char);
void FUN_00509a90();

char FUN_005092d0(char param_1)
{
    char pp;
    pp = 0;
    pp = FUN_00508490(param_1);
    switch (param_1) {
    case 1:
    case 7:
        if (pp == 1) {
            FUN_00509a90("Baton = NO");
            DAT_0054e7fa = 0;
            DAT_0066d254 = 0;
            DAT_0057b3cc = 0;
        } else {
            FUN_00509a90("Baton Failed");
        }
        break;
    }
    return pp;
}
