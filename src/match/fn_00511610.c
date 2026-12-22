// MATCH: exact
// Oracle function at virtual address 0x00511610.

int compare_unsigned(unsigned int *param_1, unsigned int *param_2)
{
    unsigned int pp;
    unsigned int mm;

    pp = *param_1;
    mm = *param_2;
    if (pp > mm) {
        return 1;
    } else {
        if (pp < mm) {
            return -1;
        } else {
            return 0;
        }
    }
}
