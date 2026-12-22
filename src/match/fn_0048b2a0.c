// MATCH: exact
// Oracle function at virtual address 0x0048b2a0.

extern char has_baton;
extern unsigned int network_mode;
extern unsigned int ticks_without_baton;
extern unsigned char DAT_0066d254;
extern unsigned int DAT_0066e53c;
extern unsigned char DAT_00718760;
extern unsigned char DAT_0071b344;
int race_step(void);
int write_link_packet(unsigned char kind, int size);

void race_timer(void)
{
    unsigned char local_4;

    local_4 = DAT_0071b344;
    if (DAT_00718760 != 0) {
    }
    else {
        if ((network_mode == 99) || (network_mode == 1)) {
            DAT_0066d254++;
            if ((7 < DAT_0066d254) && (has_baton != 0)) {
                DAT_0066d254 = 0;
                ticks_without_baton = 0;
                write_link_packet(1, 0);
            }
        }
        DAT_00718760 = 1;
        if (DAT_0066e53c != 0) {
            race_step();
        }
        DAT_00718760 = 0;
    }
}
