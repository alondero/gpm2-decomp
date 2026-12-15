// MATCH: exact
// Oracle function at virtual address 0x004ee700. Workflow: docs/MATCHING.md

__declspec(dllimport) int __stdcall GlobalAlloc(int,int);
__declspec(dllimport) int __stdcall GlobalLock(int);

int FUN_004ee700(int *out,int size)
{
    int handle;

    handle = GlobalAlloc(0,size);
    if (handle == 0) {
        return -5;
    }
    *out = GlobalLock(handle);
    out[1] = handle;
    return 0;
}
