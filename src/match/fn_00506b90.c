// MATCH: exact
// Oracle function at virtual address 0x00506b90.

struct Fun00506b90Copy {
    int words[6];
};

extern int DAT_0055d530[];
extern int DAT_0055d548;
extern int DAT_0055d54c;
extern int DAT_0055d564[];
extern int DAT_0055d5b0;
int send_packet();

void start_network_transfer(int a, int flags, int source, int mode)
{
    int this_type;
    int i;

    DAT_0055d5b0 = mode;
    DAT_0055d548 = 0;
    DAT_0055d54c = 0;
    for (i = 0; i < 4; i++) {
        DAT_0055d564[i * 6] = 0;
    }
    *(struct Fun00506b90Copy *)DAT_0055d530 = *(struct Fun00506b90Copy *)source;
    if (mode == 0) {
        this_type = 7;
    } else {
        this_type = 3;
        flags |= 2;
    }
    send_packet(this_type, 1, a, flags, DAT_0055d530, 0x84);
}
