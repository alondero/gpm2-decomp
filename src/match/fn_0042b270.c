// MATCH: exact
// Oracle function at virtual address 0x0042b270.

int contract_is_signed(int team, int role);
unsigned char * next_contract(int team, int role);

unsigned int next_contract_salary(unsigned int team, unsigned int role)
{
    int contract;

    if (contract_is_signed(team, role) != 0) {
        contract = next_contract(team, role);
        return *(unsigned int *)(contract + 2);
    }
    else {
        return 0;
    }
}
