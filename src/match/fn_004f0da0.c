// MATCH: exact
// Oracle function at virtual address 0x004f0da0.

int count_tyre_teams(char);

int computer_tyre_contract_length(char tyre_supplier)
{
    int teams_supplied;

    teams_supplied = count_tyre_teams(tyre_supplier);
    if (teams_supplied >= 5) {
        return 0x10;
    } else {
        return (5 - teams_supplied) * 2 + 0x10;
    }
}
