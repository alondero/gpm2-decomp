// MATCH: exact
// Oracle function at virtual address 0x0046d0f0.

extern char DAT_006b4780[];

int unpack_car_setup(int buffer)
{
    int the_team;
    int local_1;

    the_team = *(int *)(buffer);
    buffer += 4;
    local_1 = (int)(DAT_006b4780 + ((&*(int *)(buffer))[0] + 0) * 0x90 + the_team * 0x1b0);
    buffer += 4;
    the_team = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x2a) = *(int *)(buffer);
    buffer += 4;
    for (the_team = 0; the_team < 7; the_team++) {
        *(short *)(local_1 + the_team * 2 + 0x1c) = *(int *)(buffer);
        buffer += 4;
    }
    *(short *)(local_1 + 0x1a) = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x16) = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x18) = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x1a) = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x72) = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x76) = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x74) = *(int *)(buffer);
    buffer += 4;
    *(short *)(local_1 + 0x2c) = *(int *)(buffer);
    buffer += 4;
    *(char *)(local_1 + 0x89) = *(char *)(buffer);
    buffer += 4;
    *(char *)(local_1 + 0x8a) = *(char *)(buffer);
    buffer += 4;
    *(char *)(local_1 + 0x8b) = *(char *)(buffer);
    buffer += 4;
    *(char *)(local_1 + 0x8c) = *(char *)(buffer);
    buffer += 4;
    return buffer;
}
