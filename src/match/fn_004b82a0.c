// MATCH: exact
// Oracle function at virtual address 0x004b82a0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2ee;
extern int DAT_005ca000;
extern int DAT_005caf40;
extern int DAT_00638ba7;
extern int DAT_00645fca;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069cefc;
extern int DAT_0069cefe;
extern int DAT_0069cf08;
extern int DAT_0069cf0c;
extern int DAT_0069eb24;
extern int DAT_006adb1e;
extern int DAT_006dc7e0;
extern int DAT_00716120;
extern int DAT_0071a7ec;
int FUN_00407a50();
int FUN_0040d760();
int FUN_0041a3d0();
int FUN_0041a610();
int FUN_0042ae40();
int FUN_00441650();
int FUN_004416b0();
int FUN_00441710();
int FUN_00441770();
int FUN_004417d0();
int FUN_00455c60();
int FUN_00474f00();
int FUN_004752c0();
int FUN_00475390();
int FUN_0047e7f0();
int FUN_004ab610();
int FUN_004ab680();
int FUN_004ab760();
int FUN_004b3530();
int FUN_004bba90();
int FUN_004bbba0();
int FUN_004bbd30();
int FUN_004bf350();
int FUN_004bf630();
int FUN_004bf7b0();
int FUN_004bfa50();
int FUN_004c1130();
int FUN_004c1e10();
int FUN_004c34b0();
int FUN_004c3a60();
int FUN_004c3bb0();
int FUN_004c3c10();
int FUN_004c3c40();
int FUN_004c3d30();
int FUN_004c8680();
int FUN_004c8a80();
int FUN_004c9230();
int FUN_004c95b0();
int FUN_004c9870();
int FUN_004c9950();
int FUN_004cbd90();
int FUN_004cdda0();
int FUN_004ce040();
int FUN_004ce1c0();
int FUN_004ce400();
int FUN_004ce4c0();
int FUN_004d1750();
int FUN_004d1c00();
int FUN_004de2e0();
int FUN_004e59b0();
int FUN_005094c0();
int FUN_00509e50();
int FUN_0051e0a0();
int FUN_0051fa20();
int memset();
int rand();

int FUN_004b82a0()
{
  unsigned char local_pad[124];

  _asm mov byte ptr [ebp - 0x28], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm push 0x7f02
  _asm call FUN_00509e50
  _asm add esp, 4
  _asm mov al, byte ptr DAT_0069eb24
  _asm mov byte ptr DAT_005caf40, al
  _asm mov esi, 0x6ac440
  _asm mov edi, 0x5ca0b0
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm movsx eax, word ptr DAT_0069eb24
  _asm mov al, byte ptr [eax*2 + 0x69cf0e]
  _asm mov byte ptr DAT_005ca000, al
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004b82fe
L004b82fb:
  _asm inc dword ptr [ebp - 0x38]
L004b82fe:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004b834b
  _asm push 0
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004752c0
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov word ptr [eax*2 + 0x5c80e0], 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov word ptr [eax*4 + 0x69f626], 0
  _asm jmp L004b82fb
L004b834b:
  _asm call FUN_004c3c10
  _asm push 0
  _asm push 0
  _asm push 0
  _asm call FUN_004e59b0
  _asm add esp, 0xc
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 2
  _asm jl L004b8393
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004b8393
  _asm push 0
  _asm push 0
  _asm push 0x37
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004b8393:
  _asm push 0x5ca0a0
  _asm call FUN_004c8680
  _asm add esp, 4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004b83d4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm inc ecx
  _asm cmp eax, ecx
  _asm jg L004b83d4
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004b83e6
L004b83d4:
  _asm push -1
  _asm push 0x64
  _asm push 1
  _asm push 0
  _asm push 1
  _asm call FUN_004c3c40
  _asm add esp, 0x14
L004b83e6:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00638ba7
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm inc word ptr [eax + 0x6adb46]
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00638ba7
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x6adb53]
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00638ba7
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc word ptr [eax*4 + 0x69f2ae]
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0xc
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0x17
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0x18
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 8
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm dec eax
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm jne L004b84cf
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0x1b
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0x19
  _asm call FUN_004c3c40
  _asm add esp, 0x10
L004b84cf:
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 6
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 7
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm dec eax
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm jne L004b8516
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0x1d
  _asm call FUN_004c3c40
  _asm add esp, 0x10
L004b8516:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm dec eax
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm jne L004b85c1
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004b853c
L004b8539:
  _asm inc dword ptr [ebp - 0x38]
L004b853c:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004b8585
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004b8580
  _asm push -1
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x1f
  _asm call FUN_004c3c40
  _asm add esp, 0x10
L004b8580:
  _asm jmp L004b8539
L004b8585:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004b85ac
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm inc ecx
  _asm cmp eax, ecx
  _asm jle L004b85bc
L004b85ac:
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0x1e
  _asm call FUN_004c3c40
  _asm add esp, 0x10
L004b85bc:
  _asm call FUN_004bf350
L004b85c1:
  _asm call FUN_0047e7f0
  _asm mov word ptr DAT_006dc7e0, 0
  _asm jmp L004b85db
L004b85d4:
  _asm inc word ptr DAT_006dc7e0
L004b85db:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm cmp eax, 0xd
  _asm jge L004bac6f
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004b861c
  _asm jmp L004b85d4
L004b861c:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov word ptr [eax*2 + 0x5c80e0], 0
  _asm mov dword ptr [ebp - 0x3c], 0
  _asm jmp L004b863c
L004b8639:
  _asm inc dword ptr [ebp - 0x3c]
L004b863c:
  _asm cmp dword ptr [ebp - 0x3c], 6
  _asm jge L004b872e
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x3c]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eb5a]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004b8729
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x3c]
  _asm dec byte ptr [ecx + eax*4 + 0x69eb60]
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x3c]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eb60]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004b86e6
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x3c]
  _asm mov byte ptr [ecx + eax*4 + 0x69eb5a], 2
L004b86e6:
  _asm push -1
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x3c]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eb60]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm push 5
  _asm push 1
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x1c
L004b8729:
  _asm jmp L004b8639
L004b872e:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00474f00
  _asm add esp, 4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69ec2c]
  _asm push eax
  _asm push 0x1a
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 0x1a
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x1d4
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm push 0x21
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x785
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm push 0x21
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x7a6
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm push 0x21
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x7e8
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm push 0x21
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x7c7
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm push 0x6d
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x809
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jge L004b8937
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a1]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004b8937
  _asm mov eax, 5
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f2a8]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm mov ecx, eax
  _asm shl eax, 5
  _asm sub eax, ecx
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm push eax
  _asm push 8
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
L004b8937:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc byte ptr [eax*4 + 0x69ec0f]
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ec0f]
  _asm and eax, 0xff
  _asm cmp eax, 4
  _asm jne L004b8b6e
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ec0f], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x24], eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, word ptr [eax*4 + 0x6b3d42]
  _asm test eax, eax
  _asm jle L004b89e1
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec word ptr [eax*4 + 0x6b3d42]
L004b89e1:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, word ptr [eax*4 + 0x6ad162]
  _asm test eax, eax
  _asm jle L004b8a22
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec word ptr [eax*4 + 0x6ad162]
L004b8a22:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, word ptr [eax*4 + 0x6ac4f2]
  _asm test eax, eax
  _asm jle L004b8a63
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec word ptr [eax*4 + 0x6ac4f2]
L004b8a63:
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x14], eax
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm jl L004b8abc
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb36]
  _asm test eax, eax
  _asm jle L004b8abc
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb36]
L004b8abc:
  _asm push 1
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x14], eax
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm jl L004b8b15
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb36]
  _asm test eax, eax
  _asm jle L004b8b15
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb36]
L004b8b15:
  _asm push 2
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x14], eax
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm jl L004b8b6e
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb36]
  _asm test eax, eax
  _asm jle L004b8b6e
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb36]
L004b8b6e:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ec0e], 0
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004b8b9c
L004b8b99:
  _asm inc dword ptr [ebp - 0x38]
L004b8b9c:
  _asm cmp dword ptr [ebp - 0x38], 0x1e
  _asm jge L004b8d82
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ed20]
  _asm and eax, 0xff
  _asm cmp eax, 0xff
  _asm je L004b8d7d
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm dec byte ptr [ecx + eax*4 + 0x69edb6]
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69edb6]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004b8c48
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov byte ptr [ecx + eax*4 + 0x69ed20], 0xff
L004b8c48:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69edd4]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004b8d7d
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 0x38]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69edd4]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ed3e]
  _asm sub edx, edx
  _asm div ebx
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00407a50
  _asm add esp, 8
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69edf2]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004b8d26
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004752c0
  _asm add esp, 0xc
  _asm jmp L004b8d3c
L004b8d26:
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 3
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004752c0
  _asm add esp, 0xc
L004b8d3c:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm xor eax, eax
  _asm mov al, byte ptr [ecx + ecx*2 + 0x69d254]
  _asm imul eax, dword ptr [ebp - 4]
  _asm mov ecx, 0x64
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm push 0xa
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
L004b8d7d:
  _asm jmp L004b8b99
L004b8d82:
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004b8d91
L004b8d8e:
  _asm inc dword ptr [ebp - 0x38]
L004b8d91:
  _asm cmp dword ptr [ebp - 0x38], 0x14
  _asm jge L004b90bd
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee10]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004b8ecf
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm dec byte ptr [ecx + eax*4 + 0x69ee74]
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee74]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004b8e3a
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov byte ptr [ecx + eax*4 + 0x69ee10], 0xff
L004b8e3a:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee88]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004b8eca
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 0x38]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69ee88]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ee24]
  _asm sub edx, edx
  _asm div ebx
  _asm push eax
  _asm push 5
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
L004b8eca:
  _asm jmp L004b90b8
L004b8ecf:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee10]
  _asm and eax, 0xff
  _asm cmp eax, 0x1a
  _asm jne L004b90b8
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm dec byte ptr [ecx + eax*4 + 0x69ee74]
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee74]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004b8f6f
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov byte ptr [ecx + eax*4 + 0x69ee10], 0xff
L004b8f6f:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee88]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004b90b8
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 0x38]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69ee88]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ee24]
  _asm sub edx, edx
  _asm div ebx
  _asm push eax
  _asm push 0x1d
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0x40], 0
  _asm jmp L004b900e
L004b900b:
  _asm inc dword ptr [ebp - 0x40]
L004b900e:
  _asm cmp dword ptr [ebp - 0x40], 0x1a
  _asm jge L004b90b8
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x40]
  _asm lea ecx, [ecx + ecx*2]
  _asm add ecx, ecx
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ec30]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004b90b3
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x40]
  _asm add ecx, ecx
  _asm mov ax, word ptr [ecx + eax*4 + 0x69eccc]
  _asm and eax, 0xffff
  _asm mov ecx, dword ptr [ebp - 0x40]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm mov cl, byte ptr [ecx + edx + 0x718278]
  _asm and ecx, 0xff
  _asm add eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 0x40]
  _asm add edx, edx
  _asm mov word ptr [edx + ecx*4 + 0x69eccc], ax
L004b90b3:
  _asm jmp L004b900b
L004b90b8:
  _asm jmp L004b8d8e
L004b90bd:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a1]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004b9106
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm dec byte ptr [eax*4 + 0x69f2a1]
L004b9106:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c1e10
  _asm add esp, 4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c1130
  _asm add esp, 4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ec10], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004cbd90
  _asm add esp, 4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f972]
  _asm push eax
  _asm push 0x13
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69eb4c]
  _asm push eax
  _asm push 0x11
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69eb54]
  _asm push eax
  _asm push 0x17
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69eb40]
  _asm push eax
  _asm push 0x12
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0041a3d0
  _asm add esp, 8
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm push 0xb
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 5
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0041a3d0
  _asm add esp, 8
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm push 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 6
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0041a3d0
  _asm add esp, 8
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm push 0xd
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 7
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0041a3d0
  _asm add esp, 8
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm push 0xa
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0041a610
  _asm add esp, 4
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm push 0xe
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f512]
  _asm push eax
  _asm push 0x14
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 0xa
  _asm jl L004b9395
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f61c]
  _asm and eax, 0xffff
  _asm test eax, eax
  _asm je L004b93cf
L004b9395:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [eax*4 + 0x69f512]
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm push 9
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
L004b93cf:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f500], 0
  _asm je L004b9937
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm dec dword ptr [eax*4 + 0x69f4f8]
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f4f8], 0
  _asm jne L004b9561
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4f0]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm add eax, dword ptr [ecx*4 + 0x69f4e0]
  _asm mov dword ptr [ebp - 0x44], eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov ecx, dword ptr [ecx*4 + 0x69f4e0]
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm sub ecx, dword ptr [edx*4 + 0x69f500]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x44], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4e0]
  _asm mov dword ptr [ebp - 0x48], eax
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L004b94ea
L004b94e7:
  _asm inc dword ptr [ebp - 0x4c]
L004b94ea:
  _asm cmp dword ptr [ebp - 0x4c], 0x1f
  _asm jge L004b9546
  _asm xor ecx, ecx
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov edx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [edx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, edx
  _asm mov al, byte ptr [eax*4 + 0x69f510]
  _asm and eax, 0xff
  _asm imul eax, dword ptr [ebp - 0x48]
  _asm mov ebx, 0x640
  _asm cdq
  _asm idiv ebx
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0x44], ecx
  _asm xor ecx, ecx
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm cdq
  _asm and edx, 0x1f
  _asm add eax, edx
  _asm sar eax, 5
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0x48], ecx
  _asm jmp L004b94e7
L004b9546:
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm push 0x19
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm jmp L004b9592
L004b9561:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4fc]
  _asm push eax
  _asm push 0x19
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
L004b9592:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f4e0], 0x20
  _asm jae L004b95de
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f500], 0
  _asm jmp L004b963d
L004b95de:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f500]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov ecx, dword ptr [ecx*4 + 0x69f4e0]
  _asm shr ecx, 5
  _asm sub eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f500], eax
L004b963d:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f500]
  _asm test eax, eax
  _asm jg L004b9665
  _asm xor eax, eax
L004b9665:
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f500], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f4f8], 1
  _asm jne L004b97dd
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4f0]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm add eax, dword ptr [ecx*4 + 0x69f4e0]
  _asm mov dword ptr [ebp - 0x50], eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov ecx, dword ptr [ecx*4 + 0x69f4e0]
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm sub ecx, dword ptr [edx*4 + 0x69f500]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x50], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4e0]
  _asm mov dword ptr [ebp - 0x54], eax
  _asm mov dword ptr [ebp - 0x58], 0
  _asm jmp L004b975b
L004b9758:
  _asm inc dword ptr [ebp - 0x58]
L004b975b:
  _asm cmp dword ptr [ebp - 0x58], 0x1f
  _asm jge L004b97b7
  _asm xor ecx, ecx
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov edx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [edx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, edx
  _asm mov al, byte ptr [eax*4 + 0x69f510]
  _asm and eax, 0xff
  _asm imul eax, dword ptr [ebp - 0x54]
  _asm mov ebx, 0x640
  _asm cdq
  _asm idiv ebx
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0x50], ecx
  _asm xor ecx, ecx
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm cdq
  _asm and edx, 0x1f
  _asm add eax, edx
  _asm sar eax, 5
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0x54], ecx
  _asm jmp L004b9758
L004b97b7:
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f4fc], eax
  _asm jmp L004b9868
L004b97dd:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f510]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm imul eax, dword ptr [ecx*4 + 0x69f500]
  _asm mov ecx, 0x640
  _asm cdq
  _asm idiv ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov ecx, dword ptr [ecx*4 + 0x69f4e0]
  _asm shr ecx, 5
  _asm add eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f4fc], eax
L004b9868:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f4f8], 0
  _asm jne L004b9937
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f500], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f4fc], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f4e0], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f4f0], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f4f4], 0
L004b9937:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x24], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x10], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x14], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x34], eax
  _asm mov dword ptr [ebp - 0x20], 0
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004b9999
L004b9996:
  _asm inc dword ptr [ebp - 0x38]
L004b9999:
  _asm cmp dword ptr [ebp - 0x38], 5
  _asm jge L004b9a14
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm movsx eax, word ptr [eax + ecx*2 + 0x69d25e]
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm add edx, edx
  _asm movsx ecx, word ptr [edx + ecx*4 + 0x6ac4fc]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm add edx, edx
  _asm movsx ecx, word ptr [edx + ecx*4 + 0x6ad16c]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm add edx, edx
  _asm movsx ecx, word ptr [edx + ecx*4 + 0x6b3d4c]
  _asm add eax, ecx
  _asm add dword ptr [ebp - 0x20], eax
  _asm jmp L004b9996
L004b9a14:
  _asm add dword ptr [ebp - 0x20], 6
  _asm push 2
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004b9a35
  _asm inc dword ptr [ebp - 0x20]
L004b9a35:
  _asm mov dword ptr [ebp - 4], 5
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm imul eax, dword ptr [ebp - 0x20]
  _asm imul eax, dword ptr [ebp - 4]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 0x1b
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 8], 0
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004b9a76
L004b9a73:
  _asm inc dword ptr [ebp - 0x38]
L004b9a76:
  _asm cmp dword ptr [ebp - 0x38], 6
  _asm jge L004b9ac5
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eb5a]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x30], eax
  _asm cmp dword ptr [ebp - 0x30], 0
  _asm je L004b9ac0
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov eax, dword ptr [eax*4 + 0x7176b0]
  _asm add dword ptr [ebp - 8], eax
L004b9ac0:
  _asm jmp L004b9a73
L004b9ac5:
  _asm mov eax, dword ptr [ebp - 8]
  _asm add dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 0x1b
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0x64], 0
  _asm mov dword ptr [ebp - 0x60], 0
  _asm mov dword ptr [ebp - 0x5c], 0
  _asm mov dword ptr [ebp - 0x20], 0
  _asm jmp L004b9b05
L004b9b02:
  _asm inc dword ptr [ebp - 0x20]
L004b9b05:
  _asm cmp dword ptr [ebp - 0x20], 3
  _asm jge L004b9ba7
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004b9b1e
L004b9b1b:
  _asm inc dword ptr [ebp - 0x38]
L004b9b1e:
  _asm cmp dword ptr [ebp - 0x38], 0x13
  _asm jge L004b9ba2
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004ce4c0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L004b9b9d
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm lea eax, [eax + ecx*2]
  _asm mov ecx, dword ptr [ebp - 0x20]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47ae]
  _asm cmp eax, 5
  _asm jge L004b9b9d
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004ce400
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L004b9b9d
  _asm mov eax, 1
  _asm mov cl, byte ptr [ebp - 0x38]
  _asm shl eax, cl
  _asm mov ecx, dword ptr [ebp - 0x20]
  _asm or dword ptr [ebp + ecx*4 - 0x64], eax
L004b9b9d:
  _asm jmp L004b9b1b
L004b9ba2:
  _asm jmp L004b9b02
L004b9ba7:
  _asm cmp dword ptr [ebp - 0x64], 0
  _asm jne L004b9bc5
  _asm cmp dword ptr [ebp - 0x60], 0
  _asm jne L004b9bc5
  _asm cmp dword ptr [ebp - 0x5c], 0
  _asm je L004b9be7
L004b9bc5:
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm push eax
  _asm push 0xc
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x1c
L004b9be7:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 0x64
  _asm jge L004b9fba
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f142]
  _asm mov dword ptr [ebp - 0x68], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb5d]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004b9c7d
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 0x68], eax
  _asm mov ecx, 5
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x68], eax
L004b9c7d:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69eb68]
  _asm and eax, 0xffff
  _asm mov ecx, dword ptr [ebp - 0x68]
  _asm and ecx, 0xffff
  _asm add eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov word ptr [ecx*4 + 0x69eb68], ax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cx, word ptr [ecx*4 + 0x69eb6a]
  _asm and ecx, 0xffff
  _asm mov ax, word ptr [eax*4 + 0x69eb68]
  _asm and eax, 0xffff
  _asm cdq
  _asm idiv ecx
  _asm mov ecx, 0xa
  _asm and eax, 0xff
  _asm cdq
  _asm idiv ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb6c]
  _asm and ecx, 0xff
  _asm add eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb6c], al
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x20]
  _asm je L004b9db5
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov word ptr [eax*4 + 0x69eb68], 0
L004b9db5:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jl L004b9e7a
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm inc eax
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov word ptr [ecx*4 + 0x69f628], ax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69eb66]
  _asm and eax, 0xffff
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_006adb1e
  _asm cmp eax, ecx
  _asm je L004b9e5b
  _asm push -1
  _asm push 0
  _asm push 3
  _asm push 1
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
  _asm jmp L004b9e75
L004b9e5b:
  _asm push -1
  _asm push 1
  _asm push 3
  _asm push 1
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
L004b9e75:
  _asm jmp L004b9fba
L004b9e7a:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm dec eax
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm je L004b9fba
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm sub eax, dword ptr [ebp - 0x20]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm movsx edx, word ptr DAT_0069eb24
  _asm sub ecx, edx
  _asm imul eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb6c]
  _asm and ecx, 0xff
  _asm add eax, ecx
  _asm cmp eax, 0x64
  _asm jge L004b9f7b
  _asm push -1
  _asm push 1
  _asm push 1
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x14
  _asm call rand
  _asm shl eax, 2
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004b9f76
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, word ptr [ecx*4 + 0x6b3d42]
  _asm test eax, eax
  _asm jle L004b9f76
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c], eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec word ptr [eax*4 + 0x6b3d42]
L004b9f76:
  _asm jmp L004b9fba
L004b9f7b:
  _asm push -1
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm sub eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm push 2
  _asm push 1
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
L004b9fba:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jl L004ba030
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm dec eax
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm je L004ba030
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69eb66]
  _asm and eax, 0xffff
  _asm movsx ecx, word ptr DAT_00716120
  _asm cmp eax, ecx
  _asm je L004ba030
L004ba030:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004ba08d
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm dec eax
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm je L004ba088
  _asm push -1
  _asm push 1
  _asm mov ax, word ptr DAT_006dc7e0
  _asm push eax
  _asm push 0x22
  _asm call FUN_004c3c40
  _asm add esp, 0x10
L004ba088:
  _asm jmp L004ba11b
L004ba08d:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ba11b
  _asm mov al, byte ptr DAT_006adb1e
  _asm and eax, 0xffff00ff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov word ptr [ecx + 0x6b47fa], ax
  _asm mov al, byte ptr DAT_006adb1e
  _asm and eax, 0xffff00ff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov word ptr [ecx + 0x6b488a], ax
  _asm mov al, byte ptr DAT_006adb1e
  _asm and eax, 0xffff00ff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov word ptr [ecx + 0x6b491a], ax
L004ba11b:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f142], 0
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004ba14c
L004ba149:
  _asm inc dword ptr [ebp - 0x38]
L004ba14c:
  _asm cmp dword ptr [ebp - 0x38], 0x13
  _asm jge L004ba65c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ebcc]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm imul eax, dword ptr [ecx*4 + 0x69f14e]
  _asm mov ecx, 0x64
  _asm cdq
  _asm idiv ecx
  _asm and eax, 0xffff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm add edx, edx
  _asm mov cx, word ptr [edx + ecx*4 + 0x69eb80]
  _asm and ecx, 0xffff
  _asm add eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm add edx, edx
  _asm mov word ptr [edx + ecx*4 + 0x69eb80], ax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm add ecx, ecx
  _asm mov ax, word ptr [ecx + eax*4 + 0x69eb80]
  _asm and eax, 0xffff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm add edx, edx
  _asm mov cx, word ptr [edx + ecx*4 + 0x69eba6]
  _asm and ecx, 0xffff
  _asm cmp eax, ecx
  _asm jle L004ba657
  _asm cmp dword ptr [ebp - 0x38], 0xb
  _asm jge L004ba269
  _asm mov dword ptr [ebp - 0x20], 4
  _asm jmp L004ba270
L004ba269:
  _asm mov dword ptr [ebp - 0x20], 2
L004ba270:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eb6d]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004ba2ce
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eb6d]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L004ba31e
L004ba2ce:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x20]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eb5a]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004ba31e
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm inc byte ptr [ecx + eax*4 + 0x69eb6d]
L004ba31e:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm inc byte ptr [ecx + eax*4 + 0x69eb6d]
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ebdf]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm mov cl, byte ptr [edx + ecx*4 + 0x69eb6d]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm jg L004ba631
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004bf7b0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x3c], 0
  _asm jmp L004ba3b7
L004ba3b4:
  _asm inc dword ptr [ebp - 0x3c]
L004ba3b7:
  _asm cmp dword ptr [ebp - 0x3c], 0x10
  _asm jge L004ba48d
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0x3c]
  _asm lea eax, [eax + eax*2]
  _asm cmp dword ptr [eax*2 + 0x6b2250], 0
  _asm jl L004ba488
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0x3c]
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, 0x10
  _asm jne L004ba488
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm dec eax
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm shl ecx, 2
  _asm add ecx, dword ptr [ebp - 0x3c]
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm shl edx, 4
  _asm mov byte ptr [ecx + edx + 0x69f16c], al
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0x3c]
  _asm lea eax, [eax + eax*2]
  _asm mov ax, word ptr [eax*2 + 0x6b2254]
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov cl, byte ptr [ecx + 0x715f80]
  _asm and ecx, 0xff
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm shl edx, 4
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2 - 3]
  _asm mov word ptr [ecx*2 + 0x6b2254], ax
  _asm jmp L004ba48d
L004ba488:
  _asm jmp L004ba3b4
L004ba48d:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm add ecx, ecx
  _asm mov word ptr [ecx + eax*4 + 0x69eb80], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov byte ptr [ecx + eax*4 + 0x69ebcc], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm add ecx, ecx
  _asm mov ax, word ptr [ecx + eax*4 + 0x69eba6]
  _asm and eax, 0xffff
  _asm add eax, 0xc8
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm add edx, edx
  _asm mov word ptr [edx + ecx*4 + 0x69eba6], ax
  _asm cmp dword ptr [ebp - 0x38], 0xf
  _asm jne L004ba610
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004bf7b0
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm xor ebx, ebx
  _asm mov bl, byte ptr [eax + 0x715f80]
  _asm sub ebx, 2
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm cmp ebx, eax
  _asm jne L004ba5f1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm dec eax
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov cl, byte ptr [ecx + 0x715f80]
  _asm and ecx, 0xff
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm lea ecx, [ecx + edx*4 - 1]
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm shl edx, 4
  _asm mov byte ptr [ecx + edx + 0x69f16c], al
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0x3c]
  _asm lea eax, [eax + eax*2]
  _asm mov ax, word ptr [eax*2 + 0x6b2254]
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov cl, byte ptr [ecx + 0x715f80]
  _asm and ecx, 0xff
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm shl edx, 4
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2 - 3]
  _asm mov word ptr [ecx*2 + 0x6b2254], ax
  _asm jmp L004ba610
L004ba5f1:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eb7c], 0
L004ba610:
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 4
  _asm push 1
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
  _asm jmp L004ba657
L004ba631:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm add ecx, ecx
  _asm mov word ptr [ecx + eax*4 + 0x69eb80], 0
L004ba657:
  _asm jmp L004ba149
L004ba65c:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f14e], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ba878
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004ba6cd
  _asm mov dword ptr [ebp - 0x20], 0
  _asm jmp L004ba6d4
L004ba6cd:
  _asm mov dword ptr [ebp - 0x20], 1
L004ba6d4:
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004ba704
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm jmp L004ba73d
L004ba704:
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004ba736
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm neg eax
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm jmp L004ba73d
L004ba736:
  _asm mov dword ptr [ebp - 0x2c], 0
L004ba73d:
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004ba74c
L004ba749:
  _asm inc dword ptr [ebp - 0x38]
L004ba74c:
  _asm cmp dword ptr [ebp - 0x38], 3
  _asm jge L004ba878
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add eax, 0x23
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm lea edx, [edx + edx*8]
  _asm shl edx, 4
  _asm mov word ptr [ecx + edx + 0x6b4796], ax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx ebx, word ptr [eax + ecx + 0x6b4796]
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add ebx, eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov word ptr [eax + ecx + 0x6b4798], bx
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm je L004ba84c
  _asm mov eax, 0xd
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm lea edx, [edx + edx*8]
  _asm shl edx, 4
  _asm movsx ecx, word ptr [ecx + edx + 0x6b47aa]
  _asm sub eax, ecx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm lea edx, [edx + edx*8]
  _asm shl edx, 4
  _asm mov word ptr [ecx + edx + 0x6b47aa], ax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov dword ptr DAT_0069c994, eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov dword ptr DAT_0069c998, eax
  _asm call FUN_00455c60
L004ba84c:
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm add eax, 0x5a
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov edx, dword ptr [ebp - 0x38]
  _asm lea edx, [edx + edx*8]
  _asm shl edx, 4
  _asm mov word ptr [ecx + edx + 0x6b479a], ax
  _asm jmp L004ba749
L004ba878:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ba8df
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f504]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f4ec], eax
L004ba8df:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4ec]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f504], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm dec eax
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm jg L004ba96e
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4ec]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f508], eax
L004ba96e:
  _asm push -1
  _asm push 1
  _asm mov ax, word ptr DAT_006dc7e0
  _asm push eax
  _asm push 0x14
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x30], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov dword ptr [ebp - 0x38], eax
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 7
  _asm je L004ba9b4
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xf
  _asm jne L004bab06
L004ba9b4:
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm xor eax, eax
  _asm mov al, byte ptr [ecx*4 + 0x6b3d3c]
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 1
  _asm jne L004baa08
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eee4]
  _asm and eax, 0xff
  _asm cmp eax, 0x21
  _asm jne L004baa08
  _asm or dword ptr [ebp - 0x30], 1
L004baa08:
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm xor eax, eax
  _asm mov al, byte ptr [ecx*4 + 0x6ac4ec]
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 1
  _asm jne L004baa5c
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef18]
  _asm and eax, 0xff
  _asm cmp eax, 0x21
  _asm jne L004baa5c
  _asm or dword ptr [ebp - 0x30], 2
L004baa5c:
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm xor eax, eax
  _asm mov al, byte ptr [ecx*4 + 0x6ad15c]
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 1
  _asm jne L004baab0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef4c]
  _asm and eax, 0xff
  _asm cmp eax, 0x21
  _asm jne L004baab0
  _asm or dword ptr [ebp - 0x30], 4
L004baab0:
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm xor eax, eax
  _asm mov al, byte ptr [ecx + ecx*2 + 0x69d24c]
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 1
  _asm jne L004bab06
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef80]
  _asm and eax, 0xff
  _asm cmp eax, 0x21
  _asm jne L004bab06
  _asm or dword ptr [ebp - 0x30], 8
L004bab06:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0xc], eax
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm jl L004bab70
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm jle L004bab70
  _asm cmp dword ptr [ebp - 0x20], 3
  _asm jge L004bab70
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_0042ae40
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004bab70
  _asm or dword ptr [ebp - 0x30], 0x10
L004bab70:
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0xc], eax
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm jl L004babda
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm jle L004babda
  _asm cmp dword ptr [ebp - 0x20], 3
  _asm jge L004babda
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_0042ae40
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004babda
  _asm or dword ptr [ebp - 0x30], 0x20
L004babda:
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xc], eax
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm jle L004bac44
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 0x20], 1
  _asm jle L004bac44
  _asm cmp dword ptr [ebp - 0x20], 4
  _asm jge L004bac44
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_0042ae40
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004bac44
  _asm or dword ptr [ebp - 0x30], 0x40
L004bac44:
  _asm cmp dword ptr [ebp - 0x30], 0
  _asm je L004bac6a
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm push 0
  _asm push 7
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
L004bac6a:
  _asm jmp L004b85d4
L004bac6f:
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 6
  _asm jge L004bacae
  _asm call FUN_004ab610
  _asm mov dword ptr [ebp - 0x30], eax
  _asm call rand
  _asm imul eax, dword ptr [ebp - 0x30]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov word ptr DAT_006dc7e0, ax
  _asm jmp L004bacd7
L004bacae:
  _asm call FUN_004ab760
  _asm mov dword ptr [ebp - 0x30], eax
  _asm call rand
  _asm imul eax, dword ptr [ebp - 0x30]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov ebx, eax
  _asm call FUN_004ab610
  _asm add ebx, eax
  _asm mov word ptr DAT_006dc7e0, bx
L004bacd7:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm je L004bad2e
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004badde
L004bad2e:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb50]
  _asm and eax, 0xff
  _asm sar eax, 1
  _asm add eax, 2
  _asm mov dword ptr [ebp - 0x30], eax
  _asm call rand
  _asm imul eax, dword ptr [ebp - 0x30]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004badde
L004bad73:
  _asm call rand
  _asm lea ecx, [eax + eax*8]
  _asm lea eax, [eax + ecx*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm call FUN_004ce4c0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L004bad73
  _asm cmp dword ptr [ebp - 0x1c], 0xa
  _asm je L004bad73
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x30], eax
  _asm cmp dword ptr [ebp - 0x30], 1
  _asm jle L004badde
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm push 0x2c
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004badde:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xd
  _asm jge L004bafb4
  _asm push 0
  _asm call FUN_004c3bb0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm xor ebx, ebx
  _asm mov bx, word ptr [ecx*4 + 0x69f61c]
  _asm push 1
  _asm call FUN_004c3bb0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm xor eax, eax
  _asm mov ax, word ptr [ecx*4 + 0x69f61c]
  _asm sub ebx, eax
  _asm cmp ebx, 0x1e
  _asm jle L004bafb4
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bafb4
  _asm mov dword ptr [ebp - 0x74], 0
  _asm mov dword ptr [ebp - 0x70], 0
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm inc eax
  _asm mov dword ptr [ebp - 0x38], eax
  _asm jmp L004bae82
L004bae7f:
  _asm dec dword ptr [ebp - 0x38]
L004bae82:
  _asm cmp dword ptr [ebp - 0x38], 0
  _asm jle L004baf78
  _asm call rand
  _asm lea ecx, [eax + eax*8]
  _asm lea eax, [eax + ecx*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x70], eax
  _asm cmp dword ptr [ebp - 0x70], 0xb
  _asm jne L004baeb4
  _asm inc dword ptr [ebp - 0x70]
  _asm jmp L004baf19
L004baeb4:
  _asm cmp dword ptr [ebp - 0x70], 0x12
  _asm jne L004baec6
  _asm dec dword ptr [ebp - 0x70]
  _asm jmp L004baf19
L004baec6:
  _asm cmp dword ptr [ebp - 0x70], 0xa
  _asm jne L004baedc
  _asm mov dword ptr [ebp - 0x70], 7
  _asm jmp L004baf19
L004baedc:
  _asm cmp dword ptr [ebp - 0x70], 8
  _asm jne L004baef2
  _asm mov dword ptr [ebp - 0x70], 5
  _asm jmp L004baf19
L004baef2:
  _asm cmp dword ptr [ebp - 0x70], 9
  _asm jne L004baf08
  _asm mov dword ptr [ebp - 0x70], 7
  _asm jmp L004baf19
L004baf08:
  _asm cmp dword ptr [ebp - 0x70], 0x10
  _asm jne L004baf19
  _asm mov dword ptr [ebp - 0x70], 5
L004baf19:
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx ebx, byte ptr [eax + 0x69ced4]
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov esi, 0x7fff
  _asm cdq
  _asm idiv esi
  _asm inc eax
  _asm sub ebx, eax
  _asm mov dword ptr [ebp - 0x6c], ebx
  _asm cmp dword ptr [ebp - 0x6c], 1
  _asm jle L004baf73
  _asm mov al, byte ptr [ebp - 0x6c]
  _asm mov edx, dword ptr [ebp - 0x70]
  _asm mov byte ptr [edx + 0x69ced4], al
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm mov al, byte ptr [eax + 0x69ced4]
  _asm mov edx, dword ptr [ebp - 0x70]
  _asm mov byte ptr [edx + 0x69cee7], al
  _asm mov eax, 1
  _asm mov edx, dword ptr [ebp - 0x70]
  _asm add edx, 9
  _asm mov cl, dl
  _asm shl eax, cl
  _asm or dword ptr [ebp - 0x74], eax
L004baf73:
  _asm jmp L004bae7f
L004baf78:
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm or dword ptr DAT_0069cf08, eax
  _asm call FUN_004c95b0
  _asm cmp dword ptr [ebp - 0x74], 0
  _asm je L004bafb4
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 3
  _asm push 1
  _asm push 0
  _asm push 3
  _asm call FUN_004c3c40
  _asm add esp, 0x18
  _asm push 0
  _asm push 0
  _asm push 0x2d
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004bafb4:
  _asm push 1
  _asm call FUN_0051e0a0
  _asm add esp, 4
  _asm mov ecx, 3
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cdq
  _asm idiv ecx
  _asm test edx, edx
  _asm jne L004bafda
  _asm call FUN_004bbba0
L004bafda:
  _asm call FUN_004cdda0
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 7
  _asm je L004bafff
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xd
  _asm jne L004bb004
L004bafff:
  _asm call FUN_004bfa50
L004bb004:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xd
  _asm jne L004bb1e3
  _asm mov ebx, 0x10
  _asm call FUN_004ab680
  _asm sub ebx, eax
  _asm mov dword ptr [ebp - 0x20], ebx
  _asm cmp dword ptr [ebp - 0x20], 0xd
  _asm jle L004bb1e3
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004bb1e3
  _asm mov dword ptr [ebp - 0x18], 0x3e7
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004bb05a
L004bb057:
  _asm inc dword ptr [ebp - 0x38]
L004bb05a:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004bb0ea
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bb0e5
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f61c]
  _asm and eax, 0xffff
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm and ecx, 0xffff
  _asm cmp eax, ecx
  _asm jge L004bb0e5
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov dword ptr [ebp - 0x30], eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f61c]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x18], eax
L004bb0e5:
  _asm jmp L004bb057
L004bb0ea:
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f61c]
  _asm and eax, 0xffff
  _asm test eax, eax
  _asm jne L004bb1e3
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb5a]
  _asm and eax, 0xffff
  _asm test eax, eax
  _asm jne L004bb1e3
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb5a]
  _asm and eax, 0xffff
  _asm test eax, eax
  _asm jne L004bb1e3
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x18], eax
  _asm cmp dword ptr [ebp - 0x18], 0
  _asm jl L004bb1e3
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb5a]
  _asm and eax, 0xffff
  _asm test eax, eax
  _asm jne L004bb1e3
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm push 0x24
  _asm call FUN_004e59b0
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eb3b], 2
L004bb1e3:
  _asm inc word ptr DAT_0069eb24
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm cmp eax, ecx
  _asm jne L004bb31a
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 0x14
  _asm jle L004bb232
  _asm call FUN_004c8a80
  _asm push 0
  _asm push 0
  _asm push 0x2f
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004bb232:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0069cefc
  _asm xor ecx, ecx
  _asm mov cx, word ptr DAT_0069cefe
  _asm cmp eax, ecx
  _asm je L004bb280
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004bb272
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm inc ecx
  _asm cmp eax, ecx
  _asm jle L004bb280
L004bb272:
  _asm push 0
  _asm push 0
  _asm push 0x2e
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004bb280:
  _asm call FUN_004c3a60
  _asm push -1
  _asm push 1
  _asm push 0
  _asm push 0x64
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm mov word ptr DAT_0069eb24, 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004bb2bd
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm je L004bb315
L004bb2bd:
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004bb2cc
L004bb2c9:
  _asm inc dword ptr [ebp - 0x38]
L004bb2cc:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004bb315
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004bb310
  _asm push -1
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x22
  _asm call FUN_004c3c40
  _asm add esp, 0x10
L004bb310:
  _asm jmp L004bb2c9
L004bb315:
  _asm jmp L004bb3c4
L004bb31a:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xd
  _asm jne L004bb334
  _asm call FUN_004c34b0
  _asm jmp L004bb3c4
L004bb334:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 3
  _asm jne L004bb3c4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm test eax, eax
  _asm jne L004bb3c4
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004bb362
L004bb35f:
  _asm inc dword ptr [ebp - 0x38]
L004bb362:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004bb3c4
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bb3bf
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004c9230
  _asm add esp, 8
L004bb3bf:
  _asm jmp L004bb35f
L004bb3c4:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm je L004bb3dd
  _asm call FUN_004bbd30
  _asm jmp L004bb3f1
L004bb3dd:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm test eax, eax
  _asm je L004bb3f1
  _asm call FUN_004bf630
L004bb3f1:
  _asm call FUN_0051fa20
  _asm call FUN_004d1750
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004bb40a
L004bb407:
  _asm inc dword ptr [ebp - 0x38]
L004bb40a:
  _asm cmp dword ptr [ebp - 0x38], 0x4e
  _asm jge L004bb7eb
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004bb58d
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb22]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jge L004bb58d
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bb58d
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004ce1c0
  _asm add esp, 4
  _asm cmp eax, 1
  _asm jne L004bb58d
  _asm mov dword ptr [ebp - 0x78], 1
  _asm cmp dword ptr [ebp - 0x78], 1
  _asm jl L004bb58d
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov byte ptr [ecx + 0x6adb8b], al
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb8a], 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb8a]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x15
  _asm call FUN_004e59b0
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb8b]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb8a]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 9
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
L004bb58d:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004bb79f
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004bb79f
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004bb61b
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f4ec], 0x186a0
  _asm jae L004bb61b
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 8
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004bb61b:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm jne L004bb6b8
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bb6b8
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc byte ptr [eax*4 + 0x69f2a9]
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a9]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004bb6a8
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0xc
  _asm call FUN_004e59b0
  _asm add esp, 0xc
  _asm jmp L004bb6b8
L004bb6a8:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0xb
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004bb6b8:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xb
  _asm je L004bb6e8
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xd
  _asm je L004bb6e8
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, 0xf
  _asm jne L004bb79f
L004bb6e8:
  _asm mov dword ptr [ebp - 0x10], 0
  _asm jmp L004bb6f7
L004bb6f4:
  _asm inc dword ptr [ebp - 0x10]
L004bb6f7:
  _asm cmp dword ptr [ebp - 0x10], 0x10
  _asm jge L004bb79f
  _asm mov dword ptr [ebp - 0x2c], 1
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm shl eax, 5
  _asm cmp dword ptr [eax + 0x69def6], 0
  _asm jne L004bb790
  _asm mov dword ptr [ebp - 0x20], 0
  _asm jmp L004bb72a
L004bb727:
  _asm inc dword ptr [ebp - 0x20]
L004bb72a:
  _asm cmp dword ptr [ebp - 0x20], 0xd
  _asm jge L004bb790
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jge L004bb78b
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x10]
  _asm jne L004bb78b
  _asm mov dword ptr [ebp - 0x2c], 0
L004bb78b:
  _asm jmp L004bb727
L004bb790:
  _asm cmp dword ptr [ebp - 0x2c], 1
  _asm jne L004bb79a
L004bb79a:
  _asm jmp L004bb6f4
L004bb79f:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00638ba7
  _asm cmp eax, dword ptr [ebp - 0x38]
  _asm jne L004bb7e6
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb46]
  _asm and eax, 0xffff
  _asm cmp eax, 1
  _asm jne L004bb7e6
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x14
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004bb7e6:
  _asm jmp L004bb407
L004bb7eb:
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004bb7fa
L004bb7f7:
  _asm inc dword ptr [ebp - 0x38]
L004bb7fa:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004bb884
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bb87f
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004c9870
  _asm add esp, 8
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004c9870
  _asm add esp, 8
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004c9870
  _asm add esp, 8
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004d1c00
  _asm add esp, 8
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004d1c00
  _asm add esp, 8
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004d1c00
  _asm add esp, 8
L004bb87f:
  _asm jmp L004bb7f7
L004bb884:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm mov edi, 0x6ac440
  _asm lea esi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm call FUN_004ce040
  _asm push -1
  _asm push 0
  _asm push 1
  _asm push 0
  _asm push 9
  _asm call FUN_004c3c40
  _asm add esp, 0x14
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm jne L004bb918
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004bb8e3
L004bb8e0:
  _asm inc dword ptr [ebp - 0x38]
L004bb8e3:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004bb906
  _asm push -1
  _asm push 0
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x21
  _asm call FUN_004c3c40
  _asm add esp, 0x14
  _asm jmp L004bb8e0
L004bb906:
  _asm push -1
  _asm push 0x64
  _asm push 1
  _asm push 0
  _asm push 0x21
  _asm call FUN_004c3c40
  _asm add esp, 0x14
L004bb918:
  _asm mov word ptr DAT_006dc7e0, 0
  _asm call FUN_0040d760
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004bb935
L004bb932:
  _asm inc dword ptr [ebp - 0x38]
L004bb935:
  _asm cmp dword ptr [ebp - 0x38], 0xd
  _asm jge L004bb9e3
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004bb9de
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb45]
  _asm and eax, 0xff
  _asm cmp eax, 0xa
  _asm jne L004bb9de
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0
  _asm push 0xe
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eb44], 5
L004bb9de:
  _asm jmp L004bb932
L004bb9e3:
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 0xa
  _asm jge L004bba0e
  _asm mov dword ptr DAT_0071a7ec, 0
  _asm jmp L004bba18
L004bba0e:
  _asm mov dword ptr DAT_0071a7ec, 1
L004bba18:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004bba37
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm je L004bba49
L004bba37:
  _asm push -1
  _asm push 0x64
  _asm push 1
  _asm push 0
  _asm push 0x11
  _asm call FUN_004c3c40
  _asm add esp, 0x14
L004bba49:
  _asm push 0
  _asm push 0x22
  _asm call FUN_004b3530
  _asm add esp, 8
  _asm push 0x7f00
  _asm call FUN_00509e50
  _asm add esp, 4
  _asm call FUN_004c3d30
  _asm call FUN_004bba90
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004bba85
  _asm push 0x1e
  _asm push 0x1e
  _asm call FUN_005094c0
  _asm add esp, 8
L004bba85:
  ;
}
