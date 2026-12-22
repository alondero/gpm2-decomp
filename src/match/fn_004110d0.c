// MATCH: partial (masked 75.2%, 30 differ)
// Oracle function at virtual address 0x004110d0. Written by tools/match_decomp.py from the oracle's instructions.

extern int strlen();
extern int toupper();

int FUN_004110d0(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_c;
    unsigned char local_8;
    char pad_1[3];
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_8 = 1;
  _f.local_4 = param_1;
  for (_f.local_c = 0; strlen(param_1) > _f.local_c; _f.local_c++) {
    if (_f.local_8 != 0) {
      *(char *)(_f.local_4) = toupper(*(char *)(_f.local_4));
      _f.local_8 = 0;
    }
    switch (*(char *)(_f.local_4)) {
    case 0x20:
    case 0x2a:
    case 0x2c:
    case 0x2e:
    case 0x3a:
    case 0x3b:
      _f.local_8 = 1;
      break;
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2b:
    case 0x2d:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      break;
    }
    _f.local_4++;
  }
  return param_1;
}
