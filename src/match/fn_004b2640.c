// MATCH: exact
// Oracle function at virtual address 0x004b2640.

extern int strrchr();

void add_gps_extension(int text)
{
    int found_6;
    int j;
    int found;

    found_6 = strrchr(text, 0x5c);
    j = 0;
    found = found_6;
    if (found == 0) {
    }
    else {
        found++;
        for (j = 0; j < 8; j++) {
            if (*(char *)(found) == 0) {
                break;
            }
            if (*(char *)(found) == 0x2e) {
                break;
            }
            found++;
        }
        *(char *)(found) = 0x2e;
        found++;
        *(char *)(found) = 0x47;
        found++;
        *(char *)(found) = 0x50;
        found++;
        *(char *)(found) = 0x53;
        found++;
        *(char *)(found) = 0;
    }
}
