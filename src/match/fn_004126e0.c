// MATCH: exact
// Oracle function at virtual address 0x004126e0.

extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
int memcpy();

void FUN_004126e0(void)
{
    struct {
        int destination;
        int source;
    } s;

    s.source = DAT_006dd4f4;
    s.destination = DAT_006b75f0;
    memcpy(s.destination, s.source, 0x47b80);
}
