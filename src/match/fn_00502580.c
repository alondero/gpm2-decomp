// MATCH: exact
// Oracle function at virtual address 0x00502580.

int FUN_00502670();
int start_network_transfer();

void FUN_00502580()
{
    int header[6];

    header[4] = 1;
    start_network_transfer(0xfe, 0, header, FUN_00502670);
}
