// MATCH: exact
// Oracle function at virtual address 0x004c32f0.

unsigned int
time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds,
    int other_fraction)
{
    if (other_hours < hours) {
        return 1;
    }
    else if (hours < other_hours) {
        return 0;
    }
    if (other_minutes < (minutes + 0)) {
        return 1;
    }
    else if ((minutes + 0) < other_minutes) {
        return 0;
    }
    if (other_seconds < (seconds + 0)) {
        return 1;
    }
    else if ((seconds + 0) < other_seconds) {
        return 0;
    }
    if (other_fraction < (fraction + 0)) {
        return 1;
    }
    return 0;
}
