// MATCH: exact
// Oracle function at virtual address 0x004015f0.

extern int activate_flag;

int always_true()
{
    if (activate_flag > 0) {
        return 1;
    } else {
        return 1;
    }
}
