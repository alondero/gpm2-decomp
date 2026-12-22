// MATCH: exact
// Oracle function at virtual address 0x005080d0.

extern int sent_file_data;
extern int shown_transfer_bytes;

void clear_shown_transfer()
{
    (&sent_file_data)[1] = 4294967295;
    (&sent_file_data)[2] = 4294967295;
    shown_transfer_bytes = 4294967295;
    (&shown_transfer_bytes)[1] = 4294967295;
    (&shown_transfer_bytes)[2] = 4294967295;
    (&shown_transfer_bytes)[3] = 4294967295;
    (&shown_transfer_bytes)[4] = 4294967295;
}
