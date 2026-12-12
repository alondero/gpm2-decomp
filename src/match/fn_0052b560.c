// MATCH: exact
// Oracle function at virtual address 0x0052b560. Workflow: docs/MATCHING.md

extern signed char DAT_0069f621[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715088;
int FUN_0052b6b0();
int FUN_0052b7e0();
void FUN_00405b30();
void FUN_00405c90();
void FUN_00406630();
void FUN_00406770();
void FUN_004f7d80();
__declspec(dllimport) int __stdcall LoadStringA(int instance,int id,char *buffer,int size);

void FUN_0052b560(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    mm = 0;
    DAT_0069c998 = DAT_0069c994;
    LoadStringA(DAT_006f7348,0x277b,(char *)DAT_006dace0,0xff);
    gg = (int)DAT_006dace0;
    FUN_00405b30(gg,0x1e2,0x170,0,(int)FUN_0052b6b0,(int)FUN_0052b7e0);
    FUN_00405c90(2);
    for (pp = 0; pp < 0x1a; pp++) {
        jj = DAT_0069f621[((pp & 1) * 1) + (pp >> 1) * 3704];
        if (jj >= 0) {
            if (jj == DAT_0069c994) {
                DAT_0069c998 = DAT_00715088;
            }
            if (mm >= 0xd) {
                ww = (mm - 0xd) * 16;
            } else {
                ww = mm * 16;
            }
            FUN_00406630(jj,(mm < 0xd ? 0x23 : 0xf0) - 0xa,ww + 0x24,0xc8,0x10);
            mm++;
        }
    }
    FUN_00406770(0);
    FUN_004f7d80(0,DAT_006e932c);
}
