// MATCH: exact
// Oracle function at virtual address 0x00531b00.

int FUN_0044d6d0();
int send_plain_race_text();

void show_network_message(int handle, int text, int title, int flags)
{
    send_plain_race_text(0xfe, handle, text, title, flags);
    FUN_0044d6d0(handle, text, title, flags);
}
