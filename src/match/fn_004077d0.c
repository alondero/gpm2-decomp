// MATCH: exact
// Oracle function at virtual address 0x004077d0.

extern unsigned int DAT_00713d38;
extern unsigned int DAT_00715068;
int FUN_00407840(int slot);

void start_timer(unsigned int callback, int rate, int slot)
{
    (&DAT_00713d38)[slot] = callback;
    (&DAT_00715068)[slot] = 1000 / rate;
    FUN_00407840(slot);
}
