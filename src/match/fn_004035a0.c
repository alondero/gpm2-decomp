// MATCH: exact
// Oracle function at virtual address 0x004035a0.

int rand();

int random_below(int param_1)
{
    int the_roll;
    int bb;

    bb = 0x7fff;
    the_roll = 0;
    if (param_1 < 2) {
        return 0;
    }
    bb++;
    if (bb < 1) {
        return 0;
    }
    the_roll = rand();
    bb = the_roll * param_1 / bb;
    the_roll = bb;
    if (the_roll < 0) {
        return 0;
    }
    if (the_roll >= param_1) {
        return 0;
    }
    return the_roll;
}
