// MATCH: exact
// Oracle function at virtual address 0x00504c20.

extern char DAT_0055d430[];

int FUN_00504c20()
{
    int count;

    count = 0;
    while (*(int *)&DAT_0055d430[count * 50] == 1 && count < 5) {
        count++;
    }
    if (count >= 5) {
        return -1;
    } else {
        return count;
    }
}
