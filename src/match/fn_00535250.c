// MATCH: exact
// Oracle function at virtual address 0x00535250. Workflow: docs/MATCHING.md

extern int DAT_0054b844;
extern int DAT_0054b978;
__declspec(dllimport) int __stdcall MoveWindow(int,int,int,int,int,int);

int FUN_00535250(int param_1,int param_2,int param_3,int param_4)
{
    MoveWindow(DAT_0054b978,0,0,param_4 & 0xffff,(int)(unsigned short)((unsigned int)param_4 >> 0x10) >> 1,1);
    MoveWindow(DAT_0054b844,0,(int)(unsigned short)((unsigned int)param_4 >> 0x10) >> 1,param_4 & 0xffff,(int)(unsigned short)((unsigned int)param_4 >> 0x10) >> 1,1);
    return 0;
}
