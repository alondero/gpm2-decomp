// MATCH: exact
// Oracle function at virtual address 0x00506b60.

int start_network_transfer();

void request_transfer(int a, int flags, int header)
{
    start_network_transfer(a, flags, header, 0);
}
