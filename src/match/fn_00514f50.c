// MATCH: exact
// Oracle function at virtual address 0x00514f50.

int tyre_name_string(int compound)
{
    int aa[12] = {5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4};

    return aa[compound] + 0x1dc4;
}
