// MATCH: exact
// Oracle function at virtual address 0x00505a40. Workflow: docs/MATCHING.md

__declspec(dllimport) int __stdcall BeginPaint(int,int *);
__declspec(dllimport) int __stdcall EndPaint(int,int *);
__declspec(dllimport) int __stdcall DefWindowProcA(int,int,int,int);

int __stdcall FUN_00505a40(int param_1,int param_2,int param_3,int param_4)
{
    struct {
        int hdc;
        int paint[16];
    } aa;

    switch (param_2) {
    case 0xf:
        aa.hdc = BeginPaint(param_1,aa.paint);
        EndPaint(param_1,aa.paint);
        break;
    case 1:
        break;
    }
    return DefWindowProcA(param_1,param_2,param_3,param_4);
}
