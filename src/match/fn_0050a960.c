// MATCH: exact
// Oracle function at virtual address 0x0050a960.

extern int notice_stack[];
extern int notice_stack_count;
extern int network_player;
void FUN_0050aac0();

void FUN_0050a960()
{
    int pp;

    goto done;
    pp = (int)&notice_stack[(notice_stack_count - 1) * 7];
    if (*(int *)(pp + 4) == 1) {
        if (*(int *)(pp + network_player * 4 + 0xc) == 2) {
            FUN_0050aac0();
        }
    }
done:
    ;
}
