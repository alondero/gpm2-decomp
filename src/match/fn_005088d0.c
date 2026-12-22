// MATCH: exact
// Oracle function at virtual address 0x005088d0.

extern unsigned char DAT_00541eac;
extern int packet_count;
extern unsigned char DAT_0071b940;
extern int DAT_0071b974;
void wait_for_network();
int send_file_over_serial();

int FUN_005088d0()
{
    if (DAT_00541eac == 4 || DAT_0071b940 != 0) {
        DAT_0071b940++;
        if (DAT_0071b940 >= 0xa) {
            wait_for_network(0x7d0);
            DAT_0071b974 = 1;
            DAT_0071b940 = 0;
            packet_count = 0;
            send_file_over_serial();
            return 1;
        }
    }
    return 0;
}
