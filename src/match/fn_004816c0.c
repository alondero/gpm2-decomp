// MATCH: exact
// Oracle function at virtual address 0x004816c0.

extern char DAT_006510e0[];
extern unsigned char DAT_0067dbcc;

void FUN_004816c0(char car)
{
    DAT_006510e0[DAT_0067dbcc] = car;
    DAT_0067dbcc++;
}
