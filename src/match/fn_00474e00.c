// MATCH: exact
// Oracle function at virtual address 0x00474e00.

extern short DAT_00716250;
extern char s__c__ld_00717dc8[];
int sprintf();
int strcpy();

void FUN_00474e00(int param_1, char *param_2)
{
    struct {
        char currency;
        char padding[3];
        char buffer[52];
    } local_38;

    local_38.currency = '$';
    if (DAT_00716250 == 1) {
        local_38.currency = -0x5d;
    }
    else if (DAT_00716250 == 2) {
        local_38.currency = 'Y';
    }
    sprintf(local_38.buffer, s__c__ld_00717dc8, (int)local_38.currency, param_1);
    strcpy(param_2, local_38.buffer);
}
