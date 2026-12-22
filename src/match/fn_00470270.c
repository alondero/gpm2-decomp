// MATCH: exact
// Oracle function at virtual address 0x00470270.

extern int DAT_006803b8;
extern int DAT_006803c0;
extern int DAT_006803c4;
extern char DAT_006803d0;
extern int (*DAT_00695f04)();
extern int (*DAT_006be6f4)();
extern char DAT_006e89ef;
extern char DAT_006e8ef0;
extern int DAT_00715078;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00470430(char *param_1, unsigned int param_2);
int memmove();
int strcpy();
int strlen();

void FUN_00470270(int param_1)
{
    int local_8;

    DAT_006e8ef0 = DAT_006e89ef;
    if ((param_1 == 1) && ((&DAT_006803d0)[0] != 0)) {
        if ((DAT_006803c4 & 8) != 0) {
            strcpy(DAT_006803b8, &DAT_006803d0);
        }
        else {
            local_8 = 0;
            while (((int)strlen(&DAT_006803d0) > local_8) && ((&DAT_006803d0)[local_8] != 0)) {
                if ((&DAT_006803d0)[local_8] == ',') {
                    memmove(&DAT_006803d0 + local_8, &(&DAT_006803d0)[local_8 + 1], strlen(&(&DAT_006803d0)[local_8 + 1]) + 1);
                }
                else {
                    local_8 = local_8 + 1;
                }
            }
            strcpy(DAT_006803b8, &DAT_006803d0);
        }
    }
    FUN_00470430(DAT_006803b8, DAT_006803c4 | 2);
    DAT_00715078 = 0;
    if (DAT_006e8ef0 == '\n') {
        if (DAT_00715090 == -1) {
            DAT_00715090 = DAT_006803c0;
            (*DAT_006be6f4)();
            DAT_00715090 = 0xffffffff;
            (*DAT_006be6f4)();
        }
        else {
            DAT_00715090 = DAT_006803c0;
            (*DAT_006be6f4)();
        }
    }
    else if (DAT_00717610 == -1) {
        DAT_00717610 = DAT_006803c0;
        (*DAT_00695f04)();
        DAT_00717610 = 0xffffffff;
        (*DAT_00695f04)();
    }
    else {
        DAT_00717610 = DAT_006803c0;
        (*DAT_00695f04)();
    }
    DAT_00715090 = 9999;
    DAT_00717610 = 9999;
}
