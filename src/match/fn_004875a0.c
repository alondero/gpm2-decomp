// MATCH: exact
// Oracle function at virtual address 0x004875a0.

extern unsigned int race_clock_stopped;
int start_race_clock(void);

void resume_race_clock(void)
{
    if (race_clock_stopped != 0) {
        start_race_clock();
    }
}
