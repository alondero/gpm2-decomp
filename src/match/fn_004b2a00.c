// MATCH: exact
// Oracle function at virtual address 0x004b2a00.

extern char DAT_0061b340[];
extern char DAT_0061b341[];
extern char DAT_00629da0[];

int FUN_004b2a00(void)
{
    int this_count;
    int count;
    int i;
    int local_1;

    i = 0;
    this_count = 0;
    local_1 = 0;
    count = 0;
    while ((unsigned int)count < 0xc350) {
        if (*(unsigned char *)(DAT_0061b340 + this_count) > 0x7e) {
            for (i = 0; (unsigned int)(*(unsigned char *)(DAT_0061b340 + this_count) - 0x7f & 0xffff) > i; i++) {
                *(char *)(DAT_00629da0 + count) = *(char *)(DAT_0061b341 + this_count);
                count++;
            }
            this_count++;
            this_count++;
        }
        else {
            local_1 = *(unsigned char *)(DAT_0061b340 + this_count);
            this_count++;
            for (i = 0; (unsigned int)local_1 > i; i++) {
                *(char *)(DAT_00629da0 + count) = *(char *)(DAT_0061b340 + this_count);
                this_count++;
                count++;
            }
        }
    }
    return count;
}
