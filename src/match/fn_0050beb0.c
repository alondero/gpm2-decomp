// MATCH: exact
// Oracle function at virtual address 0x0050beb0.

extern char session_type;
void close_windows();
void FUN_0050bf00();
void begin_session();

void FUN_0050beb0()
{
    unsigned char pp;

    close_windows();
    pp = session_type;
    session_type++;
    if (pp >= 5) {
        FUN_0050bf00();
    } else {
        begin_session(0);
    }
}
