// MATCH: exact
// Oracle function at virtual address 0x00508490.

extern signed char DAT_0071b988;
extern unsigned char DAT_0055d414;
extern signed char has_baton;
extern int packet_count;

void log_network_text(char *lparam);
void store_packet(void);
char send_serial_packet(char kind);

char try_to_send(char command)
{
    char result;

    result = 0;
    if (DAT_0071b988 == 1) {
        log_network_text("Rejected Transmission - Timer in Use");
        store_packet();
        return 0;
    }
    DAT_0071b988 = 1;
    if (command == 4) {
        if (DAT_0055d414 == 0) {
            store_packet();
            DAT_0055d414 = 1;
            DAT_0071b988 = 0;
            return 0;
        }
    } else {
        if (command == 1 || command == 7) {
            goto process;
        }
        if (has_baton == 0 || packet_count != 0 || DAT_0055d414 != 0) {
            store_packet();
            DAT_0071b988 = 0;
            return 0;
        }
    }
process:
    result = send_serial_packet(command);
    DAT_0071b988 = 0;
    return result;
}
