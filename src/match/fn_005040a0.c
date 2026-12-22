// MATCH: exact
// Oracle function at virtual address 0x005040a0.

extern int shared_saves_received;
extern int shared_save_kind;
void request_transfer();

void request_shared_save(int mode)
{
    int header[6];

    shared_saves_received = 1;
    shared_save_kind = mode;
    header[4] = 0x19;
    request_transfer(0xfe, 0, header);
}
