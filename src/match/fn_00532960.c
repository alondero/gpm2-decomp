// MATCH: exact
// Oracle function at virtual address 0x00532960.
// STUCK: only the outer gate conditional differs: the oracle jumps to the
// inner return trampoline while this shape jumps directly to the epilogue.
// Best 97.3%.

extern int network_mode;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
void FUN_005329d0();

void send_race_action(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    if (network_mode == 0 || (race_view_on == 0 && session_type != 5)) {
        return;
    }
    if ((race_flags & 8) != 0) {
        return;
    }
    FUN_005329d0(param_1, param_2, param_3, param_4, param_5);
}
