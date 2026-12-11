// MATCH: exact
typedef struct {
    char pad_0000[0x000b];
    unsigned char control_000b;
    char pad_000c[0x0e6c];
} Team4ab760;

extern Team4ab760 DAT_0069eb30[];

int FUN_004ab760()
{
    int pp;
    int mm;

    mm = 0;
    pp = 0;
    for (; mm < 13; mm++) {
        if (DAT_0069eb30[mm].control_000b == 0) {
            pp++;
        }
    }
    return pp;
}
