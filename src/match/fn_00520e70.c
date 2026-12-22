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
    int *out_2;
    int the_buffer[250];
    int the_counter;

    out_2 = the_buffer;
    if (network_mode != 0 && network_player == 0) {
        *out_2 = DAT_0066e50c[0];
        out_2 += 1;
        for (the_counter = 0; the_counter < DAT_0066e50c[0] + 0; the_counter++) {
            *out_2 = DAT_0066dea0[the_counter * 4];
            out_2 += 1;
            *out_2 = DAT_0066dea4[the_counter * 4];
            out_2 += 1;
            *out_2 = DAT_0066dea8[the_counter * 4];
            out_2 += 1;
        }
        send_packet(0x42, 0, 0xfd, 0, the_buffer, (out_2 - the_buffer) * sizeof(int));
    }
}
