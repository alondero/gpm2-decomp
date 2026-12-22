// MATCH: exact
// Oracle function at virtual address 0x00533d50.

#define WIN32_LEAN_AND_MEAN
#define DdeCreateStringHandleA DdeCreateStringHandleA_hidden
#define DdeFreeStringHandle DdeFreeStringHandle_hidden
#define DdeInitializeA DdeInitializeA_hidden
#define DdeNameService DdeNameService_hidden
#include <windows.h>
typedef void *HDDEDATA;
typedef void *HSZ;
#undef DdeCreateStringHandleA
#undef DdeFreeStringHandle
#undef DdeInitializeA
#undef DdeNameService

extern int connection_window;
extern unsigned int DAT_005425bc;
extern int dde_instance_handle;
extern unsigned int DAT_005498d8;
extern int DAT_0054b97c;
extern int DAT_0054ba60;
extern unsigned char DAT_0054cb10;
extern unsigned char computer_name;
extern int DAT_0054ce80;
extern int link_window;
extern int link_instance;
extern unsigned char text_buffer;
extern int app_instance;
extern unsigned char DAT_0071c800;
extern unsigned char DAT_0071c8c8;
extern unsigned int DAT_0071c8cc;
extern int dde_instance;
extern unsigned int _DAT_0054cb58;
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_NDDEAPI_DLL_0071c8e8[];
int __stdcall DdeCreateStringHandleA(int, int, int);
int __stdcall DdeFreeStringHandle(int, int);
int __stdcall DdeInitializeA(int, int, int, int);
int __stdcall DdeNameService(int, int, int, int);
int set_cursor(int cursor_id);
HDDEDATA dde_callback();
int share_dde_name(int handle, char *param_2, int param_3, int param_4);
int create_dde_strings(int instance);
int clear_machine_names();

unsigned int start_dde(void)
{
    struct {
        char *slot2;
        char *slot1;
        char *slot0;
        HSZ hsz1;
    } s;

    set_cursor(0x7f02);
    DAT_0054b97c = LoadLibraryA(s_NDDEAPI_DLL_0071c8e8);
    if (DAT_0054b97c == (HMODULE)0x0) {
        set_cursor(0x7f00);
        LoadStringA(app_instance, 0x3e88, &text_buffer, 0xff);
        s.slot0 = &text_buffer;
        MessageBoxA((HWND)0x0, s.slot0, s_Grand_Prix_Manager_2_00715030, 0);
        return 0;
    }
    connection_window = link_window;
    DAT_005425bc = connection_window;
    dde_instance_handle = link_instance;
    DAT_0071c8cc = 0;
    _DAT_0054cb58 = 0;
    DAT_005498d8 = _DAT_0054cb58;
    DAT_0071c800 = 1;
    clear_machine_names();
    LoadStringA(dde_instance_handle, 0x3b55, &DAT_0054cb10, 0x40);
    LoadStringA(dde_instance_handle, 0x3b56, &DAT_0054ce80, 0xff);
    LoadStringA(dde_instance_handle, 0x3b57, &DAT_0054ba60, 0xff);
    if (share_dde_name(DAT_005425bc, &DAT_0054cb10, s_Grand_Prix_Manager_2_00715030, &DAT_0054ce80) == 0) {
        set_cursor(0x7f00);
        LoadStringA(app_instance, 0x3e89, &text_buffer, 0xff);
        s.slot1 = &text_buffer;
        MessageBoxA(DAT_005425bc, s.slot1, s_Grand_Prix_Manager_2_00715030, 0x10);
        return 0;
    }
    if (DdeInitializeA(&dde_instance, (void *)dde_callback, 0x9000, 0) != 0) {
        set_cursor(0x7f00);
        LoadStringA(app_instance, 0x3e8a, &text_buffer, 0xff);
        s.slot2 = &text_buffer;
        MessageBoxA(DAT_005425bc, s.slot2, s_Grand_Prix_Manager_2_00715030, 0x10);
        return 0;
    }
    create_dde_strings(dde_instance);
    s.hsz1 = DdeCreateStringHandleA(dde_instance, s_Grand_Prix_Manager_2_00715030, 0);
    DdeNameService(dde_instance, s.hsz1, (HSZ)0x0, 1);
    DdeFreeStringHandle(dde_instance, s.hsz1);
    GetComputerNameA(&computer_name, (LPDWORD)&DAT_0071c8c8);
    set_cursor(0x7f00);
    return 1;
}
