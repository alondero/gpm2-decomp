// MATCH: exact
// Oracle function at virtual address 0x004b2b00.

extern int DAT_0061b268;
extern char DAT_0061b340[];
extern char DAT_0061b341[];
extern char DAT_00629d9f[];
extern char DAT_00629da0[];
extern char DAT_00629da1[];
extern char DAT_00629da2[];

int FUN_004b2b00(void)
{
    int this_count;
    int count;
    int local_3;
    int local_1;
    int local_2;

    local_3 = 0;
    count = 0;
    this_count = 0;
    local_1 = 0;
    local_2 = 0;
    count = 0;
    this_count = 0;
    DAT_0061b268 = 0;
    while ((unsigned int)count < 0xc350) {
        switch (local_3) {
        case 0:
            if (*(unsigned char *)(DAT_0061b341 + count) == *(unsigned char *)(DAT_0061b340 + count)) {
                local_3 = 1;
                DAT_0061b268 = 2;
                local_1 = this_count;
                local_2 = *(unsigned char *)(DAT_0061b340 + count);
                *(char *)(DAT_00629da0 + local_1) = 2;
                *(char *)(DAT_00629da1 + local_1) = (char)local_2;
                this_count++;
                this_count++;
                count++;
                count++;
            }
            else {
                local_3 = 2;
                DAT_0061b268 = 3;
                local_1 = this_count;
                *(char *)(DAT_00629da0 + local_1) = 2;
                *(char *)(DAT_00629da1 + this_count) = *(char *)(DAT_0061b340 + count);
                *(char *)(DAT_00629da2 + this_count) = *(char *)(DAT_0061b341 + count);
                this_count += 3;
                count++;
                count++;
            }
            break;
        case 2:
            if (*(unsigned char *)(DAT_00629d9f + this_count) == *(unsigned char *)(DAT_0061b340 + count)) {
                (*(char *)(DAT_00629da0 + local_1))--;
                count--;
                this_count--;
                local_3 = 0;
            }
            else {
                *(char *)(DAT_00629da0 + this_count) = *(char *)(DAT_0061b340 + count);
                this_count++;
                count++;
                (*(char *)(DAT_00629da0 + local_1))++;
                DAT_0061b268++;
                if (DAT_0061b268 == 0x7f) {
                    local_3 = 0;
                }
            }
            break;
        case 1:
            if (*(unsigned char *)(DAT_0061b340 + count) == local_2) {
                (*(char *)(DAT_00629da0 + local_1))++;
                count++;
                DAT_0061b268++;
                if (DAT_0061b268 == 0x7f) {
                    *(char *)(DAT_00629da0 + local_1) = *(unsigned char *)(DAT_00629da0 + local_1) + 0x7f;
                    local_3 = 0;
                }
            }
            else {
                *(char *)(DAT_00629da0 + local_1) = *(unsigned char *)(DAT_00629da0 + local_1) + 0x7f;
                local_3 = 0;
            }
            break;
        }
    }
    if (local_3 == 1) {
        *(char *)(DAT_00629da0 + local_1) = *(unsigned char *)(DAT_00629da0 + local_1) + 0x7f;
    }
    this_count++;
    this_count++;
    return this_count;
}
