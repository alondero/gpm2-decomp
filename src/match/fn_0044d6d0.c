// MATCH: exact
// Oracle function at virtual address 0x0044d6d0.

extern unsigned int DAT_0071b33c;
extern char DAT_0067db2a;
extern char DAT_0067db2b;
extern int DAT_00713d40;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004875a0(void);
int FUN_00487760(void);

unsigned int FUN_0044d6d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    struct {
        char saved;
        char padding[3];
        int result;
        int context_copy;
        int state_copy;
    } f;

    f.state_copy = DAT_0071b33c;
    f.context_copy = DAT_00713d40;
    f.saved = DAT_0067db2a;
    DAT_0067db2a = 0;
    FUN_00487760();
    f.result = FUN_0044d760(DAT_00713d40, param_2, param_3, param_4);
    DAT_0067db2a = f.saved;
    if ((int)(char)DAT_0067db2b == 1) {
        if ((unsigned int)(unsigned char)DAT_0067db2a == 1) {
            FUN_004875a0();
        }
    }
    return f.result;
}
