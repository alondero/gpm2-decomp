// MATCH: exact
// Oracle function at virtual address 0x00536ce0. Workflow: docs/MATCHING.md

extern char DAT_0054cb10[];
extern int DAT_0071c8dc;
__declspec(dllimport) int __cdecl wsprintfA(char *,char *,...);
int __stdcall DdeCreateStringHandleA();
int __stdcall DdeConnect();
int __stdcall DdeFreeStringHandle();

int FUN_00536ce0(int param_1)
{
    struct {
        char text[24];
        int service;
        int conversation;
        int server;
    } aa;

    wsprintfA(aa.text,"\\\\%s\\NDDE$",param_1);
    aa.server = DdeCreateStringHandleA(DAT_0071c8dc,aa.text,0);
    aa.service = DdeCreateStringHandleA(DAT_0071c8dc,DAT_0054cb10,0);
    aa.conversation = DdeConnect(DAT_0071c8dc,aa.server,aa.service,0);
    DdeFreeStringHandle(DAT_0071c8dc,aa.server);
    DdeFreeStringHandle(DAT_0071c8dc,aa.service);
    return aa.conversation;
}
