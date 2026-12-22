// MATCH: exact
// Oracle function at virtual address 0x004d8130.

extern char DAT_005beb90;
int disable_control(int control);
int enable_control(int control, int redraw);
int abs();

void enable_sponsor_reply(int team, int message, unsigned int control)
{
    if ((abs((int)*(short *)(&DAT_005beb90 + (team + 0) * 0xb7c + (message + 0) * 0x2a)) != 4) || (*(int *)(&DAT_005beb90 + (team + 0) * 0xb7c + (message + 0) * 0x2a + 2) != 0)) {
        disable_control(control);
    }
    else {
        enable_control(control, 0);
    }
}
