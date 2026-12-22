// MATCH: exact
// Oracle function at virtual address 0x0046ec70.

extern char DAT_0069eb30[];
int strcpy();

void FUN_0046ec70(int team, int param_2)
{
    strcpy((int)&DAT_0069eb30[team * 3704 + param_2 * 66] + 0xafe, "???");
}
