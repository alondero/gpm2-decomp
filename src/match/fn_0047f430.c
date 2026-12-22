// MATCH: exact
// Oracle function at virtual address 0x0047f430.

int FUN_004793d0(void);
int show_merchandise_page(void);
int FUN_0047e770(void);
int FUN_0047e7d0(void);
int show_sponsor_contracts_page(void);

void FUN_0047f430(unsigned int param_1)
{
    FUN_0047e770();
    switch(param_1) {
    case 0:
        FUN_0047e7d0();
        break;
    case 1:
        show_sponsor_contracts_page();
        break;
    case 2:
        FUN_004793d0();
        break;
    case 3:
        show_merchandise_page();
        break;
    }
}
