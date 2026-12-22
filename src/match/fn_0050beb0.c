// MATCH: exact
// Oracle function at virtual address 0x0050beb0.

extern char session_type;
void FUN_004f4b30();
void FUN_0050bf00();
void FUN_0050add0();

void FUN_0050beb0()
{
    unsigned char pp;

    FUN_004f4b30();
    pp = session_type;
    session_type++;
    if (pp >= 5) {
        FUN_0050bf00();
    } else {
        FUN_0050add0(0);
    }
}
