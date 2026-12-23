// MATCH: exact
// Oracle function at virtual address 0x00504420.
// STUCK: copies all match; oracle then emits a four-instruction dead jump
// chain threading to the epilogue with no comparisons at all. Empty
// if/else-if chains emit comparisons; plain gotos do not match either.
// Best 92.0%.

void FUN_00504420(int *param_1, int *param_2)
{
    int unread;
    int the_unread;
    int unread_2;
    int this_unread;

    unread = *(int *)((int)param_1 + 0xa);
    unread_2 = *(int *)((int)param_1 + 6);
    the_unread = *param_2;
    this_unread = *(int *)((int)param_2 + 0x10);
    goto aa;
l1:
    goto end;
l2:
    goto end;
aa:
    goto end;
end:
    ;
}
