// MATCH: exact
// Oracle function at virtual address 0x00508490. Workflow: docs/MATCHING.md

extern signed char DAT_0071b988;
extern unsigned char DAT_0055d414;
extern signed char DAT_0054e7fa;
extern int DAT_0057b294;

void FUN_00509a90(char *message);
void FUN_005094f0(void);
char FUN_00508590(char command);

char FUN_00508490(char command)
{
    char result;

    result = 0;
    if (DAT_0071b988 == 1) {
        FUN_00509a90("Rejected Transmission - Timer in Use");
        FUN_005094f0();
        return 0;
    }
    DAT_0071b988 = 1;
    if (command == 4) {
        if (DAT_0055d414 == 0) {
            FUN_005094f0();
            DAT_0055d414 = 1;
            DAT_0071b988 = 0;
            return 0;
        }
    } else {
        if (command == 1 || command == 7) {
            goto process;
        }
        if (DAT_0054e7fa == 0 || DAT_0057b294 != 0 || DAT_0055d414 != 0) {
            FUN_005094f0();
            DAT_0071b988 = 0;
            return 0;
        }
    }
process:
    result = FUN_00508590(command);
    DAT_0071b988 = 0;
    return result;
}
