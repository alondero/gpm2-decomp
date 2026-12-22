// MATCH: exact
// Oracle function at virtual address 0x0050a850.

extern int notice_stack[];
extern int notice_stack_count;

void FUN_0050a850()
{
    int *pp;
    int i;

    goto done;
    pp = &notice_stack[notice_stack_count * 7];
    pp[1] = 0;
    pp[2] = 0;
    for (i = 0; i < 4; i++) {
        pp[i + 3] = 0;
    }
    notice_stack_count++;
done:
    ;
}
