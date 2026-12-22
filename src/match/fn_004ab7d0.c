// MATCH: exact
typedef struct {
    char pad_0000[0x000b];
    unsigned char control_000b;
    char pad_000c[0x076a];
    unsigned char quality_0776;
    char pad_0777[0x0701];
} Team4ab7d0;

extern Team4ab7d0 DAT_0069eb30[];

int best_computer_team(int first, int maximum)
{
    int the_result;
    int the_quality_0776;

    the_quality_0776 = -1;
    the_result = -1;
    for (; first < 13; first++) {
        if (DAT_0069eb30[first].quality_0776 <= maximum &&
            DAT_0069eb30[first].quality_0776 > the_quality_0776 &&
            DAT_0069eb30[first].control_000b == 0) {
            the_quality_0776 = DAT_0069eb30[first].quality_0776;
            the_result = first;
        }
    }
    return the_result;
}
