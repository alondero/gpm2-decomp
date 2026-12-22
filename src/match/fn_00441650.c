// MATCH: exact
// Oracle function at virtual address 0x00441650.

#include "staff.h"

int find_designer(int team)
{
    int designer;

    for (designer = 0; designer < 0x20; designer++) {
        if ((char)designers[designer].team == team) {
            return designer;
        }
    }
    return 0xe;
}
