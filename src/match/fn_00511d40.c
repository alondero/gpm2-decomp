// MATCH: exact
// Oracle function at virtual address 0x00511d40.

extern int unused_0;
extern unsigned char driver_message_first[];
extern short focus_car;
extern char driver_message_shown[];
extern unsigned char driver_messages[];
extern unsigned char driver_message_next[];
extern short race_message_shown;
void show_race_message();

void show_older_message(void)
{
    int pp;
    int mm;
    int *jj;
    int ww;

    mm = driver_message_first[focus_car];
    pp = driver_message_next[focus_car];
    jj = (int *)&driver_message_shown[focus_car];
    if (race_message_shown < 9) {
        race_message_shown++;
        show_race_message(0, race_message_shown);
    }
    if (mm == pp) {
        return;
    }
    if (*jj == mm) {
        return;
    }
    ww = *jj;
    (*jj)--;
    if (ww == 0) {
        *jj = 9;
    }
    show_race_message(1, driver_messages[*jj + focus_car * 10] + 1000);
}
