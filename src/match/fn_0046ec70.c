// MATCH: exact
// Oracle function at virtual address 0x0046ec70.

extern char DAT_0069eb30[];
int strcpy();

void clear_setup_name(int team, int seat)
{
    strcpy((int)&DAT_0069eb30[team * 3704 + seat * 66] + 0xafe, "???");
}
