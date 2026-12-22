// MATCH: exact
// Oracle function at virtual address 0x004d6120.

extern char DAT_0069f4ec;
extern short DAT_006dc7e0;
int FUN_004ce500(void);

void FUN_004d6120(int param_1)
{
    switch(param_1) {
    case 0:
        FUN_004ce500();
        break;
    case 1:
        *(unsigned int *)(&DAT_0069f4ec + (int)(short)DAT_006dc7e0 * 0xe78) = 0;
        break;
    }
}
