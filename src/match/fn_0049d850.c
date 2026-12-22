// MATCH: exact
// Oracle function at virtual address 0x0049d850.

extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;

extern int DAT_006b75f0;
extern int DAT_006dd4f4;

void FUN_0049d850(int p1, int row, int width, int height)
{
    int dd;
    int nn;
    int rr;
    int ii;

    dd = DAT_006b75f0;
    nn = DAT_006dd4f4;
    ii = 0;
    rr = row * 0x280 + p1;
    for (; height >= 0; height--) {
        for (ii = width; ii >= 0; ii--) {
            *(char *)(rr + nn) = *(char *)(rr + dd);
            rr++;
        }
        rr += 0x27f;
        rr -= -(-width);
    }
}
