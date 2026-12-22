// MATCH: exact
// Oracle function at virtual address 0x0050beb0.

extern char session_type;
void close_windows();
void end_race_session();
void begin_session();

void next_session()
{
    unsigned char pp;

    close_windows();
    pp = session_type;
    session_type++;
    if (pp >= 5) {
        end_race_session();
    } else {
        begin_session(0);
    }
}
