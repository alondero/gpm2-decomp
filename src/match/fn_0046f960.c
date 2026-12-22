// MATCH: partial (masked 98.5%, 7 differ)
// Oracle function at virtual address 0x0046f960. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_0068039c;
extern int DAT_006803a0;
extern int DAT_006803a8;
extern int DAT_006803bc;
extern int DAT_006803c4;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_006803c9;
extern char DAT_006803d0[];
extern char DAT_006803d1[];
extern char DAT_00715078[];
extern int DAT_00715090;
extern int DAT_00717610;
extern int DAT_00717ca4;
extern char DAT_00717cbc[];
extern int FUN_00404210(char);
extern int FUN_00407d40();
extern int FUN_00470270();
extern int FUN_00470430();
extern int FUN_004b2dc0();
__declspec(dllimport) int __stdcall GetKeyState(int);
extern int memset();
extern int strcat();
extern int strcpy();
extern int strlen();
extern int strncpy();
extern int tolower();

void FUN_0046f960(void)
{
#pragma pack(push, 1)
  struct {
    int local_e8;
    int local_e4;
    int local_e0;
    char local_dc[1];
    char local_db[51];
    char local_a8;
    char local_a7;
    char pad_1[49];
    char local_75[1];
    char local_74;
    char pad_2[51];
    char local_40[52];
    int local_c;
    int local_8;
    char local_4;
    char pad_3[3];
  } _f;
#pragma pack(pop)

  _f.local_c = 0;
  _f.local_4 = *(char *)DAT_00715078;
  _f.local_8 = 0;
  if (((short)GetKeyState(0x14) & 1) != 0) {
    _f.local_c = 1;
  }
  if (((short)GetKeyState(0x10) & 0x8000) != 0) {
    if (_f.local_c == 1) {
      _f.local_c = 0;
    }
    else {
      _f.local_c = 1;
    }
  }
  switch (*(int *)DAT_00715078) {
  case 0x2d:
    DAT_006803c8 = 1 - DAT_006803c8;
    break;
  case 0x25:
    if (((short)GetKeyState(0x11) & 0x8000) != 0) {
      DAT_0068039c = 0;
    }
    else {
      if ((unsigned int)DAT_0068039c > 0) {
        DAT_0068039c--;
      }
    }
    DAT_006803c9 = 0;
    break;
  case 0x27:
    if (((short)GetKeyState(0x11) & 0x8000) != 0) {
      DAT_0068039c = strlen((int)DAT_006803d0);
    }
    else {
      if ((unsigned int)strlen((int)DAT_006803d0) > DAT_0068039c) {
        DAT_0068039c++;
      }
    }
    DAT_006803c9 = 0;
    break;
  case 9:
    _f.local_8 = 1;
    DAT_00717ca4++;
    DAT_00715090 = -1;
    DAT_00717610 = -1;
    break;
  case 0xd:
    _f.local_8 = 1;
    DAT_00717ca4 = 0;
    break;
  case 0x1b:
    _f.local_8 = 2;
    DAT_00717ca4 = 0;
    break;
  case 0x24:
    DAT_0068039c = 0;
    DAT_006803c9 = 0;
    break;
  case 0x23:
    DAT_0068039c = strlen((int)DAT_006803d0);
    DAT_006803c9 = 0;
    break;
  case 8:
    if (((short)GetKeyState(0x11) & 0x8000) != 0) {
      strcpy((int)_f.local_40, (int)(DAT_006803d0 + DAT_0068039c));
      strcpy((int)DAT_006803d0, (int)_f.local_40);
      DAT_0068039c = 0;
    }
    else {
      if (DAT_0068039c != 0) {
        memset((int)&_f.local_74, 0, 0x32);
        if ((unsigned int)DAT_0068039c > 1) {
          strncpy((int)&_f.local_74, (int)DAT_006803d0, DAT_0068039c - 1);
        }
        else {
          _f.local_74 = 0;
        }
        *(char *)(_f.local_75 + DAT_0068039c) = 0;
        strcat((int)&_f.local_74, (int)(DAT_006803d0 + DAT_0068039c));
        strcpy((int)DAT_006803d0, (int)&_f.local_74);
        DAT_0068039c--;
      }
    }
    DAT_006803c9 = 0;
    break;
  case 0x2e:
    memset((int)&_f.local_a8, 0, 0x32);
    if (((short)GetKeyState(0x11) & 0x8000) != 0) {
      *(char *)(DAT_006803d0 + DAT_0068039c) = 0;
      break;
    }
    else {
      if (DAT_0068039c != 0) {
        strncpy((int)&_f.local_a8, (int)DAT_006803d0, DAT_0068039c);
        *(char *)((char *)&_f.local_a8 + DAT_0068039c) = 0;
      }
      else {
        _f.local_a8 = 0;
        _f.local_a7 = 0;
      }
    }
    if ((unsigned int)strlen((int)DAT_006803d0) > DAT_0068039c) {
      strcat((int)&_f.local_a8, (int)(DAT_006803d0 + DAT_0068039c + 1));
    }
    strcpy((int)DAT_006803d0, (int)&_f.local_a8);
    DAT_006803c9 = 0;
    break;
  case 0x60:
  case 0x61:
  case 0x62:
  case 0x63:
  case 0x64:
  case 0x65:
  case 0x66:
  case 0x67:
  case 0x68:
  case 0x69:
    *(int *)DAT_00715078 -= 0x30;
    break;
  }
  _f.local_4 = 0;
  if ((unsigned int)*(int *)DAT_00715078 >= 0x41 && (unsigned int)*(int *)DAT_00715078 <= 0x5a && (DAT_006803c4 & 8) != 0) {
    if (_f.local_c == 0) {
      _f.local_4 = tolower(*(int *)DAT_00715078);
    }
    else {
      _f.local_4 = *(char *)DAT_00715078;
    }
  }
  else {
    if (((unsigned int)*(int *)DAT_00715078 >= 0x30 && (unsigned int)*(int *)DAT_00715078 <= 0x39) || *(int *)DAT_00715078 == 0xbc) {
      if (*(int *)DAT_00715078 == 0xbc) {
        _f.local_4 = 0x2c;
      }
      else {
        _f.local_4 = *(char *)DAT_00715078;
      }
    }
    else {
      if (*(int *)DAT_00715078 == 0x20 && (DAT_006803c4 & 8) != 0) {
        _f.local_4 = 0x20;
      }
    }
  }
  if (DAT_006803c9 == 0 && (unsigned int)strlen((int)DAT_006803d0) >= DAT_006803bc) {
    _f.local_4 = 0;
  }
  if (_f.local_4 != 0) {
    if (DAT_006803c9 == 1) {
      *(char *)DAT_006803d0 = 0;
      DAT_0068039c = 0;
    }
    DAT_006803c9 = 0;
    if (DAT_006803c8 == 0) {
      if (FUN_00404210(_f.local_4) + FUN_00407d40((int)DAT_006803d0, 0) + 0xa < DAT_006803a8 - DAT_006803a0) {
        if (DAT_0068039c != 0) {
          strncpy((int)_f.local_dc, (int)DAT_006803d0, DAT_0068039c);
        }
        *(char *)(_f.local_dc + DAT_0068039c) = _f.local_4;
        *(char *)(_f.local_db + DAT_0068039c) = 0;
        strcat((int)_f.local_dc, (int)(DAT_006803d0 + DAT_0068039c));
        strcpy((int)DAT_006803d0, (int)_f.local_dc);
        DAT_0068039c++;
      }
      else {
        FUN_004b2dc0("SystemExclamation");
      }
    }
    else {
      _f.local_e8 = FUN_00407d40((int)DAT_006803d0, 0);
      _f.local_e4 = FUN_00404210(*(char *)(DAT_006803d0 + DAT_0068039c));
      _f.local_e0 = FUN_00404210(_f.local_4);
      if (*(char *)(DAT_006803d0 + DAT_0068039c) == 0) {
        _f.local_e4 = 0;
      }
      if (DAT_006803a8 - DAT_006803a0 > _f.local_e0 + _f.local_e8 + 0xa - _f.local_e4) {
        if ((unsigned int)(strlen((int)DAT_006803d0) - 1) > DAT_0068039c && strlen((int)DAT_006803d0) != 0) {
          if (*(char *)(DAT_006803d0 + DAT_0068039c) == 0) {
            *(char *)(DAT_006803d1 + DAT_0068039c) = 0;
          }
          *(char *)(DAT_006803d0 + DAT_0068039c) = _f.local_4;
          DAT_0068039c++;
        }
        else {
          if (*(char *)(DAT_006803d0 + DAT_0068039c) == 0) {
            *(char *)(DAT_006803d1 + DAT_0068039c) = 0;
          }
          *(char *)(DAT_006803d0 + DAT_0068039c) = _f.local_4;
          DAT_0068039c++;
        }
      }
      else {
        FUN_004b2dc0((int)DAT_00717cbc);
      }
    }
  }
  if (_f.local_8 != 0) {
    FUN_00470270(_f.local_8);
  }
  else {
    FUN_00470430((int)DAT_006803d0, DAT_006803c4 | 7);
  }
}
