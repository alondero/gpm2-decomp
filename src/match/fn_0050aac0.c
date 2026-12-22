// MATCH: exact
// Oracle function at virtual address 0x0050aac0.

extern int notice_stack[];
extern int notice_stack_count;

void FUN_0050aac0()
{
    char aa[20];

    goto done;
    if (notice_stack_count != 0) {
        *(int *)&aa[14] = notice_stack[(notice_stack_count - 1) * 7];
        *(int *)&aa[2] = 0xc;
        aa[0] = 1;
        notice_stack_count--;
    }
done:
    ;
}
