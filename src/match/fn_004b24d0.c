// MATCH: exact
// Oracle function at virtual address 0x004b24d0.

int setup_change_work(int part, int other_part)
{
    int i;
    int count;

    count = 0;
    if (*(short *)(other_part + 0x2a) != *(short *)(part + 0x2a)) {
        count = count + 0x19;
    }
    else {
        for (i = 0; i < *(short *)(other_part + 0x2a); i = i + 1) {
            if (*(short *)(other_part + 0x1c + i * 2) != *(short *)(part + 0x1c + i * 2)) {
                count = count + 1;
            }
        }
    }
    if (*(short *)(other_part + 0x16) != *(short *)(part + 0x16)) {
        count = count + ((int)*(short *)(other_part + 0x18) - (int)*(short *)(part + 0x18));
    }
    if (*(short *)(other_part + 0x18) != *(short *)(part + 0x18)) {
        count = count + ((int)*(short *)(other_part + 0x18) - (int)*(short *)(part + 0x18));
    }
    if (*(short *)(other_part + 0x2c) != *(short *)(part + 0x2c)) {
        count = count + 5;
    }
    for (i = 0; i < 4; i = i + 1) {
        if (*(unsigned char *)(i + 0x89 + other_part) != *(unsigned char *)(i + 0x89 + part)) {
            count = count + 10;
        }
    }
    if (*(short *)(other_part + 0x72) != *(short *)(part + 0x72)) {
        count = count + 5;
    }
    if (*(short *)(other_part + 0x76) != *(short *)(part + 0x76)) {
        count = count + 5;
    }
    return count;
}
