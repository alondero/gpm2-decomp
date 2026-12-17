// MATCH: exact
// Oracle function at virtual address 0x00411d80. Workflow: docs/MATCHING.md

extern char DAT_006e9328;
extern char DAT_007153fc;
extern char DAT_00715c44;
int FUN_00411de0();
int strncmp();

void FUN_00411d80(char *param_1,int param_2)
{
  if ((DAT_006e9328 == 0xb) && (strncmp(param_1,&DAT_00715c44,3) != 0)) {
    DAT_007153fc = 0;
  }
  FUN_00411de0(param_1,0,0,0x280,0x1cc,param_2);
  return;
}
