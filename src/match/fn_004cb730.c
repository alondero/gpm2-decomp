// MATCH: exact
// Oracle function at virtual address 0x004cb730.

extern int stand_in_drivers;
int memcpy();

void keep_stand_in_drivers(int buffer, int size)
{
    memcpy(&stand_in_drivers, buffer, size);
}
