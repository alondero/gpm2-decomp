// MATCH: exact
typedef struct {
    char pad_0000[0x000b];
    unsigned char control_000b;
    char pad_000c[0x0e6c];
} Team4ab760;

extern Team4ab760 DAT_0069eb30[];

int count_computer_teams()
{
    int count;
    int i;

    i = 0;
    count = 0;
    for (; i < 13; i++) {
        if (DAT_0069eb30[i].control_000b == 0) {
            count++;
        }
    }
    return count;
}
