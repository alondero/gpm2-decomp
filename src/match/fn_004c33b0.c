// MATCH: exact
// Oracle function at virtual address 0x004c33b0.

unsigned int finisher_is_ahead(int buffer, int finisher)
{
    if (*(short *)(finisher + 6) > *(short *)(buffer + 6)) {
        return 1;
    }
    else {
        if (*(short *)(finisher + 6) < *(short *)(buffer + 6)) {
            return 0;
        }
    }
    if (*(short *)(finisher + 8) > *(short *)(buffer + 8)) {
        return 1;
    }
    else {
        if (*(short *)(finisher + 8) < *(short *)(buffer + 8)) {
            return 0;
        }
    }
    if (*(short *)(finisher + 10) > *(short *)(buffer + 10)) {
        return 1;
    }
    else {
        if (*(short *)(finisher + 10) < *(short *)(buffer + 10)) {
            return 0;
        }
    }
    if (*(short *)(finisher + 0xc) > *(short *)(buffer + 0xc)) {
        return 1;
    }
    return 0;
}
