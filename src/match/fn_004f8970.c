// MATCH: exact
// Oracle function at virtual address 0x004f8970.

extern unsigned char DAT_0071b344;

void lower_message_box_count(void)
{
    if (DAT_0071b344 != 0) {
        --DAT_0071b344;
    }
}
