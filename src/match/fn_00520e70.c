// MATCH: exact
// Oracle function at virtual address 0x00520e70.

extern int network_player;
extern int network_mode;
extern int DAT_0066dea0[];
extern int DAT_0066dea4[];
extern int DAT_0066dea8[];
extern int DAT_0066e50c[];
void send_packet();

void FUN_00520e70(void)
{
    struct {
        int counter;
        int buffer[250];
        int *out;
    } s;

    s.out = s.buffer;
    if (network_mode != 0 && network_player == 0) {
        *s.out = DAT_0066e50c[0];
        s.out += 1;
        for (s.counter = 0; s.counter < DAT_0066e50c[0] + 0; s.counter++) {
            *s.out = DAT_0066dea0[s.counter * 4];
            s.out += 1;
            *s.out = DAT_0066dea4[s.counter * 4];
            s.out += 1;
            *s.out = DAT_0066dea8[s.counter * 4];
            s.out += 1;
        }
        send_packet(0x42, 0, 0xfd, 0, s.buffer, (s.out - s.buffer) * sizeof(int));
    }
}
