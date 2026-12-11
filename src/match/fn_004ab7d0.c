// MATCH: exact
typedef struct {
    char pad_0000[0x000b];
    unsigned char control_000b;
    char pad_000c[0x076a];
    unsigned char quality_0776;
    char pad_0777[0x0701];
} Team4ab7d0;

extern Team4ab7d0 DAT_0069eb30[];

int FUN_004ab7d0(int first, int maximum)
{
    int pp;
    int mm;

    mm = -1;
    pp = -1;
    for (; first < 13; first++) {
        if (DAT_0069eb30[first].quality_0776 <= maximum &&
            DAT_0069eb30[first].quality_0776 > mm &&
            DAT_0069eb30[first].control_000b == 0) {
            mm = DAT_0069eb30[first].quality_0776;
            pp = first;
        }
    }
    return pp;
}
