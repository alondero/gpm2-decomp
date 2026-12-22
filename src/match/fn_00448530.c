// MATCH: exact
// Oracle function at virtual address 0x00448530. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_0069c900;
extern int DAT_006e932c;
extern char DAT_0071625a;
extern int FUN_00448800();
extern int FUN_004488d0();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_00448530(void)
{

  return;
  DAT_0069c900 = 0;
  if (DAT_0071625a != 0) {
    SetTimer(DAT_006e932c, 6, 0xea60, 0);
    FUN_00448800(1, 1);
  }
  else {
    FUN_004488d0();
  }
}
