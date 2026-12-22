// MATCH: exact
// Oracle function at virtual address 0x0047f2a0.

extern int page_choice_1;
extern char DAT_0069ec30[];

int sponsors_free_time(int team)
{
    int i;
    int this_result;
    int local_1;

    i = 0;
    local_1 = page_choice_1;
    this_result = 0x64;
    for (; i < 0x1a; i++) {
        this_result -= *(unsigned char *)((int)((unsigned int)(int)DAT_0069ec30 + (team * 0xe78)) + i * 6);
    }
    return this_result;
}
