// MATCH: exact
// Oracle function at virtual address 0x00538620. Workflow: docs/MATCHING.md

__declspec(dllimport) int __stdcall SendMessageA(int,int,int,int);
void free();

void FUN_00538620(int param_1)
{
    int pp;
    int mm;
    int jj;

    pp = SendMessageA(param_1,0x18b,0,0);
    for (jj = 0; jj < (pp + 0); jj++) {
        mm = SendMessageA(param_1,0x199,jj,0);
        if (mm != 0) {
            free(mm);
        }
    }
}
