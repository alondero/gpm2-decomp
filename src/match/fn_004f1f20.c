// MATCH: exact
// Oracle function at virtual address 0x004f1f20.

int count_spares_teams(char);

int computer_spares_contract_length(char parts_supplier)
{
    int pp;

    pp = count_spares_teams(parts_supplier);
    if (pp >= 5) {
        return 0x10;
    } else {
        return (5 - pp) * 2 + 0x10;
    }
}
