// MATCH: exact
// Oracle function at virtual address 0x00509f70.

extern int DAT_0071b9ec;
void close_notice();
void set_cursor();

void FUN_00509f70()
{
    if (DAT_0071b9ec != 0) {
        close_notice();
    }
    set_cursor(0x7f00);
}
