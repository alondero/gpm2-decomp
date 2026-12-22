// MATCH: exact
// Oracle function at virtual address 0x00412720.

extern int framebuffer;
extern int DAT_0067d820;
int memcpy();

void FUN_00412720()
{
    int aa;
    int nn;

    aa = framebuffer;
    nn = DAT_0067d820;
    memcpy(nn, aa, 0x47b80);
}
