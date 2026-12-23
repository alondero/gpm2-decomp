// MATCH: exact
// Oracle function at virtual address 0x00507bf0.

extern int transfer_was_cancelled;

int __fastcall transfer_idle(int transfer)
{
    if (transfer_was_cancelled != 0) {
        return -605;
    } else {
        return 0;
    }
}
