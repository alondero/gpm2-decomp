// MATCH: exact
// Oracle function at virtual address 0x00531b00.

int FUN_0044d6d0();
int FUN_00531b40();

void show_network_message(int handle, int text, int title, int flags)
{
    FUN_00531b40(0xfe, handle, text, title, flags);
    FUN_0044d6d0(handle, text, title, flags);
}
