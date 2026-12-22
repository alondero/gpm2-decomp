// MATCH: exact
// Oracle function at virtual address 0x004c3230.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern int unused_15;
extern int unused_16;
extern int unused_17;
extern int unused_18;
extern int unused_19;
extern int unused_20;
extern int unused_21;

unsigned int
time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds,
    int other_fraction)
{
    if (hours < other_hours) return 1;
    else if (other_hours < hours) return 0;
    if (minutes < other_minutes) return 1;
    else if (other_minutes < minutes) return 0;
    if (seconds < other_seconds) return 1;
    else if (other_seconds < seconds) return 0;
    if (other_fraction > fraction) return 1;
    return 0;
}
