// MATCH: exact
// Oracle function at virtual address 0x004cbca0.

extern char DAT_0069eb30;
extern short invented_name_number;
extern char invented_names;
extern char staff_kind;
int next_invented_name(void);
int invent_replacement(void);
int rand();
int strcpy();

void invent_department_head(int team, int param_2)
{
    int pointer;

    staff_kind = (unsigned char)param_2;
    invent_replacement();
    pointer = (int)&DAT_0069eb30 + team * 0xe78 + (param_2 - 4) * 0x34 + 0x3b4;
    *(char *)pointer = 0x20;
    *(char *)(pointer + 6) = 1;
    *(int *)(pointer + 2) = 25000;
    *(int *)(pointer + 8) = 500;
    *(int *)(pointer + 0xc) = 5000;
    *(char *)(pointer + 0x10) = ((rand() * 10) / 0x7fff) +
        ((rand() * 10) / 0x7fff) + 0x14;
    *(char *)(pointer + 0x11) = (char)((rand() * 5) / 0x7fff);
    next_invented_name();
    strcpy((char *)(pointer + 0x12), &invented_names + (int)(short)invented_name_number * 0x14);
}
