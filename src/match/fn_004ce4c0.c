// MATCH: exact
// Oracle function at virtual address 0x004ce4c0.

int component_has_choice(int index)
{
    if (index == 8 || index == 0x10 || index == 9)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}
