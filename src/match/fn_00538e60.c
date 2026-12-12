// MATCH: partial
// Oracle function at virtual address 0x00538e60. Workflow: docs/MATCHING.md

extern int DAT_005425d0;
int FUN_00538440(int,int,int,int,int);
void FUN_00538f30();
void FUN_005391f0();

int FUN_00538e60(void)
{
    struct {
        int third;
        int second;
        unsigned int rate;
        int result;
    } s;

    s.rate = 0x61a8;
    do {
        s.second = 0;
        s.third = 0;
        s.result = FUN_00538440((int)&s.second,(int)&s.third,1,(int)&DAT_005425d0,(int)&s.rate);
        if (s.result == 0x8877001e) {
            continue;
        }
        if (s.result != 0) {
            break;
        }
        if (s.rate < 1 || s.rate >= 4) {
            break;
        }
        if (s.second == 0) {
            FUN_00538f30((int)&DAT_005425d0,s.rate,s.second,s.third);
        } else {
            FUN_005391f0((int)&DAT_005425d0,s.rate,s.second,s.third);
        }
    } while (1);
    return s.result;
}
