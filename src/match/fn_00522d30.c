// MATCH: exact
// Oracle function at virtual address 0x00522d30.

int memcpy();

int append_result(int times, int buffer)
{
    if (*(short *)(times + 0x30c) < 0x1e) {
        memcpy((char *)times + *(short *)(times + 0x30c) * 0x1a, buffer, 0x1a);
        ++*(short *)(times + 0x30c);
        return 1;
    } else {
        return 0;
    }
}
