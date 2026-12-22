// MATCH: exact
// Oracle function at virtual address 0x004415c0.

int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);
int find_commercial_manager(int param_1);

void FUN_004415c0(unsigned int param_1, unsigned int param_2)
{
    switch(param_1) {
    case 4:
        find_designer(param_2);
        break;
    case 5:
        find_engineer(param_2);
        break;
    case 6:
        find_mechanic(param_2);
        break;
    case 7:
        find_commercial_manager(param_2);
        break;
    }
}
