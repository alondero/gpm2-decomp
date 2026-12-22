// MATCH: exact
// Oracle function at virtual address 0x004b2640.

extern int strrchr();

void add_gps_extension(int text)
{
    int local_1;
    int j;
    int local_2;

    local_1 = strrchr(text, 0x5c);
    j = 0;
    local_2 = local_1;
    if (local_2 == 0) {
    }
    else {
        local_2++;
        for (j = 0; j < 8; j++) {
            if (*(char *)(local_2) == 0) {
                break;
            }
            if (*(char *)(local_2) == 0x2e) {
                break;
            }
            local_2++;
        }
        *(char *)(local_2) = 0x2e;
        local_2++;
        *(char *)(local_2) = 0x47;
        local_2++;
        *(char *)(local_2) = 0x50;
        local_2++;
        *(char *)(local_2) = 0x53;
        local_2++;
        *(char *)(local_2) = 0;
    }
}
