// MATCH: exact
// Oracle function at virtual address 0x004c33b0.

unsigned int FUN_004c33b0(int buffer, int param_2)
{
    if (*(short *)(param_2 + 6) > *(short *)(buffer + 6)) {
        return 1;
    }
    else {
        if (*(short *)(param_2 + 6) < *(short *)(buffer + 6)) {
            return 0;
        }
    }
    if (*(short *)(param_2 + 8) > *(short *)(buffer + 8)) {
        return 1;
    }
    else {
        if (*(short *)(param_2 + 8) < *(short *)(buffer + 8)) {
            return 0;
        }
    }
    if (*(short *)(param_2 + 10) > *(short *)(buffer + 10)) {
        return 1;
    }
    else {
        if (*(short *)(param_2 + 10) < *(short *)(buffer + 10)) {
            return 0;
        }
    }
    if (*(short *)(param_2 + 0xc) > *(short *)(buffer + 0xc)) {
        return 1;
    }
    return 0;
}
