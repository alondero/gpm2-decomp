// MATCH: exact
// Oracle function at virtual address 0x00535ee0.

extern char DAT_0054ccc4[];

int find_machine_by_conversation(int conversation)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (*(int *)&DAT_0054ccc4[i * 70] == conversation) {
            break;
        }
    }
    return i;
}
