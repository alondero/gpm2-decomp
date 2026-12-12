// MATCH: exact
// Oracle function at virtual address 0x005144a0. Workflow: docs/MATCHING.md

extern char DAT_006dd4f8;
extern int DAT_0069c99c;
void FUN_0049d850();
int FUN_00514530();
int sprintf();
void FUN_004039a0();
void FUN_0044d6a0();

void FUN_005144a0(int param_1)
{
    struct {
        int value;
        char text[100];
    } aa;

    if (param_1 != 0) {
        FUN_0049d850(0xfb,0x72,0x16,0x10);
    }
    DAT_006dd4f8 = 0xb;
    aa.value = FUN_00514530(DAT_0069c99c);
    sprintf(aa.text,"%d",aa.value);
    FUN_004039a0(aa.text,0xfb,0x72,0);
    if (param_1 != 0) {
        FUN_0044d6a0(0xfb,0x72,0x16,0x10);
    }
}
