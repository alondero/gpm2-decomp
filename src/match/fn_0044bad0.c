// MATCH: exact
// Oracle function at virtual address 0x0044bad0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00548778;
extern int DAT_0054e6c0;
extern int DAT_0054e7f2;
extern int DAT_0054e7f6;
extern int DAT_006973dc;
extern int DAT_0069c994;
extern int DAT_006be744;
extern int DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern int DAT_007205f4;
extern int DAT_007208a0;
int FUN_00406e20();
int FUN_0043b8a0();
int FUN_00446c30();
int FUN_0044bad0();
int FUN_0044c8e0();
int FUN_0044d760();
int FUN_004fce80();
int FUN_00509e50();
int FUN_0050ab10();
int FUN_0050ab30();
int FUN_00538320();
int FUN_005386a0();
int FUN_00538730();
int FUN_005387b0();
int _strnicmp();
int free();
int strchr();
int strcpy();
int strlen();
int strstr();

int FUN_0044bad0()
{
  unsigned char local_pad[232];

  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L0044bb05
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm jmp L0044bb19
L0044bb05:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0xdc], eax
L0044bb19:
  _asm cmp dword ptr [ebp - 0xdc], 0xa
  _asm jne L0044bb75
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm inc dword ptr [ebp - 0xd4]
  _asm mov eax, dword ptr DAT_006973dc
  _asm cmp dword ptr [ebp - 0xd4], eax
  _asm jl L0044bb52
  _asm mov dword ptr [ebp - 0xd4], 0
L0044bb52:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 5
  _asm mov dword ptr DAT_00715090, eax
  _asm call FUN_0044bad0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov dword ptr DAT_0069c994, eax
  _asm jmp L0044c063
L0044bb75:
  _asm cmp dword ptr DAT_00715090, 0
  _asm jl L0044bd14
  _asm cmp dword ptr DAT_00715090, 2
  _asm jg L0044bd14
  _asm cmp dword ptr DAT_00715090, 0
  _asm je L0044bcd3
  _asm mov eax, dword ptr DAT_0069c994
  _asm cmp dword ptr [eax*4 + 0x69c8d0], 0
  _asm je L0044bcd3
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov eax, dword ptr [eax*4 + 0x69c8d0]
  _asm mov ecx, 0x5487c0
  _asm mov edx, dword ptr [eax]
  _asm mov dword ptr [ecx], edx
  _asm mov edx, dword ptr [eax + 4]
  _asm mov dword ptr [ecx + 4], edx
  _asm mov edx, dword ptr [eax + 8]
  _asm mov dword ptr [ecx + 8], edx
  _asm mov eax, dword ptr [eax + 0xc]
  _asm mov dword ptr [ecx + 0xc], eax
  _asm mov dword ptr DAT_00548778, 0x5487c0
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov dword ptr DAT_0054e6c0, eax
  _asm push 3
  _asm push 0x717468
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x69c9b0]
  _asm push eax
  _asm call _strnicmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm jne L0044bc23
  _asm mov dword ptr DAT_0054e7f2, 0
  _asm jmp L0044bcc9
L0044bc23:
  _asm push 3
  _asm push 0x717470
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x69c9b0]
  _asm push eax
  _asm call _strnicmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm jne L0044bc5c
  _asm mov dword ptr DAT_0054e7f2, 1
  _asm jmp L0044bcc9
L0044bc5c:
  _asm push 3
  _asm push 0x717478
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x69c9b0]
  _asm push eax
  _asm call _strnicmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm jne L0044bc95
  _asm mov dword ptr DAT_0054e7f2, 2
  _asm jmp L0044bcc9
L0044bc95:
  _asm push 3
  _asm push 0x71747c
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x69c9b0]
  _asm push eax
  _asm call strstr
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0044bcc9
  _asm mov dword ptr DAT_0054e7f2, 3
L0044bcc9:
  _asm mov dword ptr DAT_0054e7f6, 0x7530
L0044bcd3:
  _asm mov dword ptr [ebp - 0xd4], 0
  _asm jmp L0044bce8
L0044bce2:
  _asm inc dword ptr [ebp - 0xd4]
L0044bce8:
  _asm mov eax, dword ptr DAT_006973dc
  _asm cmp dword ptr [ebp - 0xd4], eax
  _asm jge L0044bd14
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov eax, dword ptr [eax*4 + 0x69c8d0]
  _asm push eax
  _asm call free
  _asm add esp, 4
  _asm jmp L0044bce2
L0044bd14:
  _asm mov eax, dword ptr DAT_00715090
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm jmp L0044c037
L0044bd24:
  _asm push 4
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm call FUN_0043b8a0
  _asm jmp L0044c063
L0044bd38:
  _asm mov dword ptr [ebp - 0xd4], 0
  _asm push 0x7f02
  _asm call FUN_00509e50
  _asm add esp, 4
  _asm call FUN_0050ab10
  _asm call FUN_005386a0
  _asm test eax, eax
  _asm je L0044bdeb
  _asm call FUN_00538320
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm sub dword ptr [ebp - 0xd8], 0x12
  _asm sub dword ptr [ebp - 0xd8], 0xa
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm cmp dword ptr DAT_0054e7f6, eax
  _asm jbe L0044bd97
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov dword ptr DAT_0054e7f6, eax
L0044bd97:
  _asm push 0x7f02
  _asm call FUN_00509e50
  _asm add esp, 4
  _asm push 0
  _asm push 0x717480
  _asm call FUN_005387b0
  _asm add esp, 8
  _asm test eax, eax
  _asm je L0044bdcf
  _asm call FUN_004fce80
  _asm mov dword ptr [ebp - 0xd4], 1
  _asm jmp L0044bde6
L0044bdcf:
  _asm call FUN_00538730
  _asm call FUN_0050ab30
  _asm push 0x7f00
  _asm call FUN_00509e50
  _asm add esp, 4
L0044bde6:
  _asm jmp L0044be04
L0044bdeb:
  _asm call FUN_0050ab30
  _asm call FUN_00538730
  _asm push 4
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm call FUN_0043b8a0
L0044be04:
  _asm cmp dword ptr [ebp - 0xd4], 0
  _asm jne L0044be52
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3e99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6dace0
  _asm push 0
  _asm push 0x715030
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L0044be52:
  _asm jmp L0044c063
L0044be57:
  _asm mov dword ptr [ebp - 0xd4], 0
  _asm push 0x716848
  _asm lea eax, [ebp - 0xd0]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov ebx, 0xc8
  _asm lea eax, [ebp - 0xd0]
  _asm push eax
  _asm call strlen
  _asm add esp, 4
  _asm sub ebx, eax
  _asm mov dword ptr [ebp - 4], ebx
  _asm lea eax, [ebp - 4]
  _asm push eax
  _asm push 0
  _asm lea eax, [ebp - 0xd0]
  _asm push eax
  _asm call strchr
  _asm add esp, 8
  _asm push eax
  _asm call dword ptr DAT_007205f4
  _asm call FUN_005386a0
  _asm test eax, eax
  _asm je L0044bf1f
  _asm call FUN_00538320
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm sub dword ptr [ebp - 0xd8], 0x12
  _asm sub dword ptr [ebp - 0xd8], 0xa
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm cmp dword ptr DAT_0054e7f6, eax
  _asm jbe L0044beed
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov dword ptr DAT_0054e7f6, eax
L0044beed:
  _asm push 1
  _asm lea eax, [ebp - 0xd0]
  _asm push eax
  _asm call FUN_005387b0
  _asm add esp, 8
  _asm test eax, eax
  _asm je L0044bf1a
  _asm call FUN_004fce80
  _asm call FUN_0044c8e0
  _asm mov dword ptr [ebp - 0xd4], 1
L0044bf1a:
  _asm jmp L0044bf2e
L0044bf1f:
  _asm push 4
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm call FUN_0043b8a0
L0044bf2e:
  _asm cmp dword ptr [ebp - 0xd4], 0
  _asm jne L0044bf81
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3e99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6dace0
  _asm push 0
  _asm push 0x715030
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm call FUN_00538730
L0044bf81:
  _asm jmp L0044c063
L0044bf86:
  _asm mov eax, dword ptr DAT_00715090
  _asm sub eax, 5
  _asm cmp eax, dword ptr DAT_0069c994
  _asm je L0044c02d
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr DAT_00715090
  _asm sub eax, 5
  _asm mov dword ptr DAT_0069c994, eax
  _asm push 1
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 0x3a9a
  _asm push 0
  _asm push 5
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, eax
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, dword ptr DAT_006be744
  _asm add eax, 0x20
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, 5
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e5724]
  _asm push eax
  _asm call FUN_00446c30
  _asm add esp, 0x1c
  _asm push 1
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm push 0x3a9a
  _asm push 1
  _asm push 5
  _asm mov eax, dword ptr DAT_0069c994
  _asm add eax, eax
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, dword ptr DAT_006be744
  _asm add eax, 0x20
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm add eax, 5
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e5724]
  _asm push eax
  _asm call FUN_00446c30
  _asm add esp, 0x1c
L0044c02d:
  _asm jmp L0044c063
  _asm jmp L0044c063
L0044c037:
  _asm cmp dword ptr [ebp - 0xe8], 0
  _asm je L0044bd24
  _asm cmp dword ptr [ebp - 0xe8], 1
  _asm je L0044bd38
  _asm cmp dword ptr [ebp - 0xe8], 2
  _asm je L0044be57
  _asm jmp L0044bf86
L0044c063:
  ;
}
