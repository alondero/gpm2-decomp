// MATCH: exact
// Oracle function at virtual address 0x00536ce0.

extern char DAT_0054cb10[];
extern int dde_instance;
__declspec(dllimport) int __cdecl wsprintfA(char *, char *, ...);
int __stdcall DdeCreateStringHandleA();
int __stdcall DdeConnect();
int __stdcall DdeFreeStringHandle();

int FUN_00536ce0(int param_1)
{
    int the_server;
    int the_conversation;
    char text_6[24];
    int the_service;

    wsprintfA(text_6, "\\\\%s\\NDDE$", param_1);
    the_server = DdeCreateStringHandleA(dde_instance, text_6, 0);
    the_service = DdeCreateStringHandleA(dde_instance, DAT_0054cb10, 0);
    the_conversation = DdeConnect(dde_instance, the_server, the_service, 0);
    DdeFreeStringHandle(dde_instance, the_server);
    DdeFreeStringHandle(dde_instance, the_service);
    return the_conversation;
}
