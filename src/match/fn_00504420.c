// MATCH: exact
// Oracle function at virtual address 0x00504420. Workflow: docs/MATCHING.md
// STUCK: copies all match; oracle then emits a four-instruction dead jump
// chain threading to the epilogue with no comparisons at all. Empty
// if/else-if chains emit comparisons; plain gotos do not match either.
// Best 92.0%.

void FUN_00504420(int *param_1, int *param_2)
{
    int jj;
    int mm;
    int pp;
    int ww;

    jj = *(int *)((int)param_1 + 0xa);
    pp = *(int *)((int)param_1 + 6);
    mm = *param_2;
    ww = *(int *)((int)param_2 + 0x10);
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
