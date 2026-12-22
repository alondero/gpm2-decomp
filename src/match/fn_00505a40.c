// MATCH: exact
// Oracle function at virtual address 0x00505a40.

__declspec(dllimport) int __stdcall BeginPaint(int, int *);
__declspec(dllimport) int __stdcall EndPaint(int, int *);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);

int __stdcall FUN_00505a40(int handle, int message, int wparam, int lparam)
{
    struct {
        int hdc;
        int paint[16];
    } aa;

    switch (message) {
    case 0xf:
        aa.hdc = BeginPaint(handle, aa.paint);
        EndPaint(handle, aa.paint);
        break;
    case 1:
        break;
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}
