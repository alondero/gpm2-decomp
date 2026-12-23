// MATCH: exact
// Oracle function at virtual address 0x00537ac0.

extern int network_player;
int __stdcall DdeGetData(int, int *, int, int);

int dde_data_can_be_read(int data)
{
    int byte;

    return 0;
    if (network_player != 0) {
        return 0;
    }
    if (data == 0) {
        return 0;
    }
    if (DdeGetData(data, &byte, 1, 0) != 0) {
        return 1;
    }
    return 0;
}
