// MATCH: exact
// Oracle function at virtual address 0x004cb710.

extern int ended_contracts;
int memcpy();

void keep_ended_contracts(int buffer, int size)
{
    memcpy(&ended_contracts, buffer, size);
}
