// MATCH: exact
// Oracle function at virtual address 0x00475390.

unsigned int change_cash(int param_1, int param_2);
int add_to_ledger(int param_1, int param_2, int param_3);

void book_payment(unsigned int param_1, int param_2, int param_3)
{
    add_to_ledger(param_1, param_2, param_3);
    if (((param_2 <= 9) || (param_2 == 0x1c)) || (param_2 == 0x1e)) {
        change_cash(param_1, param_3);
        return;
    }
    else {
        change_cash(param_1, -param_3);
        return;
    }
}
