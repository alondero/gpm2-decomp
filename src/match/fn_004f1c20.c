// MATCH: exact
// Oracle function at virtual address 0x004f1c20.

int count_tyre_teams(char);

int computer_fuel_contract_length(char tyre_supplier)
{
    int aa;

    aa = count_tyre_teams(tyre_supplier);
    return (4 - aa) * 2 + 0x10;
}
