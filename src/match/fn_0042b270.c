// MATCH: exact
// Oracle function at virtual address 0x0042b270.

int FUN_0042ae40(int param_1, int param_2);
unsigned char * FUN_0042aef0(int param_1, int param_2);

unsigned int FUN_0042b270(unsigned int param_1, unsigned int param_2)
{
    int iVar1;

    if (FUN_0042ae40(param_1, param_2) != 0) {
        iVar1 = FUN_0042aef0(param_1, param_2);
        return *(unsigned int *)(iVar1 + 2);
    }
    else {
        return 0;
    }
}
