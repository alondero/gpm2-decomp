// MATCH: exact
// Oracle function at virtual address 0x00407840. Workflow: docs/MATCHING.md

__declspec(dllimport) int __stdcall SetTimer(int,int,int,int);
extern int DAT_006e932c;
extern int DAT_00715060;
extern int DAT_00715068;

void FUN_00407840(int param_1)

{
  if (SetTimer(DAT_006e932c,1,(&DAT_00715068)[param_1],0) != 0) {
    DAT_00715060 = 1;
  }
  else {
    (&DAT_00715068)[param_1] = 0;
    DAT_00715060 = 0;
  }
}
