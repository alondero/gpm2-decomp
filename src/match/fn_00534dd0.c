// MATCH: exact
// Oracle function at virtual address 0x00534dd0.

extern int allocation_count;
int realloc();

int resize(int *param_1, int param_2)
{
    int pp;

    pp = realloc(*param_1, param_2);
    if (pp == 0) {
        return 8;
    }
    if (param_2 == 0) {
        allocation_count--;
    } else {
        if (*param_1 == 0) {
            allocation_count++;
        }
    }
    *param_1 = pp;
    return 0;
}
