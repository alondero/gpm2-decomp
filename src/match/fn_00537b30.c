// MATCH: exact
// Oracle function at virtual address 0x00537b30.

extern int network_player;
int dde_data_can_be_read();
int __stdcall DdeFreeDataHandle(int);

void free_dde_data(int data)
{
    return;
    if (network_player != 0) goto end;
    if (dde_data_can_be_read(data) != 0) {
        DdeFreeDataHandle(data);
    }
end:;
}
