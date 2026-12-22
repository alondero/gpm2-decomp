// MATCH: exact
// Oracle function at virtual address 0x005040a0.

extern int DAT_00589fd0;
extern int DAT_00589fc0;
void request_transfer();

void request_shared_save(int mode)
{
    int header[6];

    DAT_00589fd0 = 1;
    DAT_00589fc0 = mode;
    header[4] = 0x19;
    request_transfer(0xfe, 0, header);
}
