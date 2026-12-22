// MATCH: exact
// Oracle function at virtual address 0x004e5610.

unsigned int compare_high_scores(int param_1, int param_2)
{
    int the_first;
    int the_second;

    the_first = param_1;
    the_second = param_2;
    if (*(short *)(the_second + 0x2a) > (*(short *)(the_first + 0x2a))) {
        return 0xffffffff;
    }
    if (*(short *)(the_second + 0x2a) < (*(short *)(the_first + 0x2a))) {
        return 1;
    }
    if (*(short *)(the_second + 0x2c) < (*(short *)(the_first + 0x2c))) {
        return 0xffffffff;
    }
    if (*(short *)(the_second + 0x2c) > (*(short *)(the_first + 0x2c))) {
        return 1;
    }
    if (*(short *)(the_second + 0x2e) < (*(short *)(the_first + 0x2e))) {
        return 0xffffffff;
    }
    if (*(short *)(the_second + 0x2e) > (*(short *)(the_first + 0x2e))) {
        return 1;
    }
    return 0;
}
