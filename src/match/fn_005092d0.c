// MATCH: exact
// Oracle function at virtual address 0x005092d0.

extern unsigned char DAT_0054e7fa;
extern int DAT_0057b3cc;
extern unsigned char DAT_0066d254;
char FUN_00508490(char);
void log_network_text();

char FUN_005092d0(char param_1)
{
    char result;
    result = 0;
    result = FUN_00508490(param_1);
    switch (param_1) {
    case 1:
    case 7:
        if (result == 1) {
            log_network_text("Baton = NO");
            DAT_0054e7fa = 0;
            DAT_0066d254 = 0;
            DAT_0057b3cc = 0;
        } else {
            log_network_text("Baton Failed");
        }
        break;
    }
    return result;
}
