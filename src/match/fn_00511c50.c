// MATCH: exact
// Oracle function at virtual address 0x00511c50.

extern int unused_0;
extern unsigned char driver_message_first[];
extern short focus_car;
extern char driver_message_shown[];
extern unsigned char driver_messages[];
extern unsigned char driver_message_next[];
extern short race_message_shown;
void show_race_message();

void show_newer_message(void)
{
    int pp;
    int mm;
    int *jj;

    mm = driver_message_first[focus_car];
    pp = driver_message_next[focus_car];
    jj = (int *)&driver_message_shown[focus_car];
    if (race_message_shown > 0) {
        race_message_shown--;
        show_race_message(0, race_message_shown);
    }
    if (mm == pp) {
        return;
    }
    if (*jj + 1 == pp || (*jj == 9 && pp == 0)) {
        return;
    }
    (*jj)++;
    if (*jj == 10) {
        *jj = 0;
    }
    show_race_message(1, driver_messages[*jj + focus_car * 10] + 1000);
}
