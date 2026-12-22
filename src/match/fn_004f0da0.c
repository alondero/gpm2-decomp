// MATCH: exact
// Oracle function at virtual address 0x004f0da0.

int count_tyre_teams(char);

int computer_tyre_contract_length(char tyre_supplier)
{
    int pp;

    pp = count_tyre_teams(tyre_supplier);
    if (pp >= 5) {
        return 0x10;
    } else {
        return (5 - pp) * 2 + 0x10;
    }
}
