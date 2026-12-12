// MATCH: exact
// Oracle function at virtual address 0x00538da0. Workflow: docs/MATCHING.md

struct Fun00538da0Copy {
    int words[4];
};

int malloc();
__declspec(dllimport) int __stdcall SendMessageA(int,int,int,int);

int __stdcall FUN_00538da0(int object,int unused,int flags,int window)
{
    int copy;
    int result;
    int target;

    target = window;
    if (flags & 1) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    copy = malloc(0x10);
    if (copy == 0) {
        return 0;
    }
    *(struct Fun00538da0Copy *)copy = *(struct Fun00538da0Copy *)(object + 8);
    result = SendMessageA(target,0x180,0,*(int *)(object + 0x30));
    SendMessageA(target,0x19a,result,copy);
    return 1;
}
