// MATCH: partial
// Oracle function at virtual address 0x0044fe90. Workflow: docs/MATCHING.md
// STUCK: oracle folds the mask into one `and dword ptr [eax+base], imm` memory
// operation; VC2 splits indexed `arr[i] &= mask` into load/and/store with the
// index recomputed. Tried byte-array cast indexing, int-array indexing, and a
// pointer local - none fold. Best 82.1%.

extern char DAT_00692fac[];
void FUN_0044eb90();

void FUN_0044fe90(int param_1, int param_2)
{
    *(int *)&DAT_00692fac[param_1 * 64] &= 0xfffffffc;
    if (param_2 != 0) {
        FUN_0044eb90(param_1, 0);
    } else {
        FUN_0044eb90(param_1, 4);
    }
}
