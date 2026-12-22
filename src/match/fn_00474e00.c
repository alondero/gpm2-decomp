// MATCH: exact
// Oracle function at virtual address 0x00474e00.

extern short currency_choice;
extern char s__c__ld_00717dc8[];
int sprintf();
int strcpy();

void currency_amount_text(int param_1, char *text)
{
    char the_buffer[52];
    char the_currency;

    the_currency = '$';
    if (currency_choice == 1) {
        the_currency = -0x5d;
    }
    else if (currency_choice == 2) {
        the_currency = 'Y';
    }
    sprintf(the_buffer, s__c__ld_00717dc8, (int)the_currency, param_1);
    strcpy(text, the_buffer);
}
