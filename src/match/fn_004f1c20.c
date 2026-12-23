// MATCH: exact
// Oracle function at virtual address 0x004f1c20.

int count_tyre_teams(char);

int computer_fuel_contract_length(char tyre_supplier)
{
    int teams_supplied;

    teams_supplied = count_tyre_teams(tyre_supplier);
    return (4 - teams_supplied) * 2 + 0x10;
}
