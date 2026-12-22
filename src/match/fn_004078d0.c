// MATCH: exact
// Oracle function at virtual address 0x004078d0.

extern unsigned int DAT_00715068;
extern unsigned int DAT_0071506c;
extern unsigned int _DAT_00715060;
int FUN_00407840(int param_1);

void FUN_004078d0(void)
{
    if (DAT_0071506c != 0) {
        FUN_00407840(1);
    }
    else {
        if (DAT_00715068 != 0) {
            FUN_00407840(0);
        }
        else {
            _DAT_00715060 = 0;
        }
    }
}
