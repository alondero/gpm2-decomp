// MATCH: exact
// Oracle function at virtual address 0x00538e60.

extern int direct_play_message;
int receive_direct_play(int, int, int, int, int);
void direct_play_system_message();
void receive_link_packet();

int poll_link_messages(void)
{
    int the_result;
    unsigned int the_rate;
    int the_second;
    int this_third;

    the_rate = 0x61a8;
    do {
        the_second = 0;
        this_third = 0;
        the_result = receive_direct_play((int)&the_second, (int)&this_third, 1, (int)&direct_play_message, (int)&the_rate);
        if (the_result == 0x8877001e) {
            continue;
        }
        if (the_result == 0 && (the_rate >= 1 || the_rate >= 4)) {
            if (the_second == 0) {
                direct_play_system_message((int)&direct_play_message, the_rate, the_second, this_third);
            } else {
                receive_link_packet((int)&direct_play_message, the_rate, the_second, this_third);
            }
        } else {
            goto loop_exit;
        }
    } while (1);
loop_exit:
    return the_result;
}
