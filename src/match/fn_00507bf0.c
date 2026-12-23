// MATCH: exact
// Oracle function at virtual address 0x00507bf0.

#include "zmodem.h"

extern int transfer_was_cancelled;

int __fastcall transfer_idle(struct zmodem_transfer *transfer)
{
    if (transfer_was_cancelled != 0) {
        return -605;
    } else {
        return 0;
    }
}
