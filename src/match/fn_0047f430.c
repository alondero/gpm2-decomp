// MATCH: exact
// Oracle function at virtual address 0x0047f430.

int FUN_004793d0(void);
int FUN_0047c680(void);
int FUN_0047e770(void);
int FUN_0047e7d0(void);
int FUN_0047f7e0(void);

void FUN_0047f430(unsigned int param_1)
{
    FUN_0047e770();
    switch(param_1) {
    case 0:
        FUN_0047e7d0();
        break;
    case 1:
        FUN_0047f7e0();
        break;
    case 2:
        FUN_004793d0();
        break;
    case 3:
        FUN_0047c680();
        break;
    }
}
