// MATCH: exact
// Oracle function at virtual address 0x0050cd80. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern int DAT_0064745c;
extern int DAT_0066d18d;
extern int DAT_0066d18e;
extern int DAT_0066d190;
extern int DAT_0066d192;
extern int DAT_0066d193;
extern int DAT_0066d194;
extern int DAT_0066d196;
extern int DAT_0066d200;
extern int DAT_0066d252;
extern int DAT_0066d26a;
extern int DAT_006811a0;
extern int DAT_0069eb24;
int FUN_0049d630();
int FUN_004a0a20();
int FUN_0050f5f0();
int FUN_0050ffe0();
int FUN_005111e0();
int FUN_00511300();
int FUN_005115b0();
int FUN_0051f8a0();
int FUN_00521730();
int FUN_00522da0();
int memset();
int qsort();
int rand();

int FUN_0050cd80()
{
  unsigned char local_pad[648];

  _asm mov dword ptr [ebp - 0x288], 0
  _asm mov dword ptr [ebp - 0x180], 0
  _asm mov byte ptr [ebp - 8], 0
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0050cdc3
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L0050cdc3
  _asm jmp L0050f5eb
L0050cdc3:
  _asm push 0
  _asm call FUN_004a0a20
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x180], eax
  _asm movsx eax, word ptr DAT_0064745c
  _asm cmp eax, -1
  _asm je L0050ce26
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm cmp eax, 2
  _asm jl L0050ce26
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_0050ffe0
  _asm add esp, 4
  _asm jmp L0050f5eb
  _asm jmp L0050cf02
L0050ce26:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm add eax, 3
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x1e]
  _asm cmp eax, ecx
  _asm jge L0050ce7f
  _asm movsx eax, word ptr DAT_0064745c
  _asm cmp eax, -1
  _asm je L0050cf02
L0050ce7f:
  _asm movsx eax, word ptr DAT_0064745c
  _asm cmp eax, -1
  _asm je L0050ceee
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov dword ptr [ebp - 0x180], eax
  _asm movsx eax, word ptr DAT_006811a0
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 4], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 6], 0x87
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov byte ptr [eax + 0x647460], 0
L0050ceee:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_0050f5f0
  _asm add esp, 4
  _asm jmp L0050f5eb
L0050cf02:
  _asm mov dword ptr [ebp - 0x18], 0
  _asm jmp L0050cf11
L0050cf0e:
  _asm inc dword ptr [ebp - 0x18]
L0050cf11:
  _asm cmp dword ptr [ebp - 0x18], 0x27
  _asm jge L0050cf4a
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x502]
  _asm test eax, eax
  _asm jne L0050cf45
  _asm jmp L0050cf4a
L0050cf45:
  _asm jmp L0050cf0e
L0050cf4a:
  _asm mov dword ptr [ebp - 0xbc], 0
  _asm jmp L0050cf5f
L0050cf59:
  _asm inc dword ptr [ebp - 0xbc]
L0050cf5f:
  _asm cmp dword ptr [ebp - 0xbc], 0x27
  _asm jge L0050cf9f
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x502]
  _asm cmp eax, 8
  _asm jne L0050cf9a
  _asm jmp L0050cf9f
L0050cf9a:
  _asm jmp L0050cf59
L0050cf9f:
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050cfb4
L0050cfae:
  _asm inc dword ptr [ebp - 0x180]
L0050cfb4:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x180]
  _asm jle L0050d431
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_0049d630
  _asm add esp, 4
  _asm mov al, byte ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov byte ptr [ebp + ecx*2 - 0x268], al
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x2e]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x3a]
  _asm lea eax, [ecx + eax*2]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x24]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4802]
  _asm mov dword ptr [ebp - 0x16c], eax
  _asm mov ecx, 0x64
  _asm mov eax, dword ptr [ebp - 0x16c]
  _asm sub edx, edx
  _asm div ecx
  _asm lea ecx, [eax*2]
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov edx, eax
  _asm shl eax, 9
  _asm add eax, edx
  _asm add eax, edx
  _asm lea eax, [eax + eax*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov ebx, 0xa
  _asm movsx eax, word ptr [eax + edx + 0x5a2]
  _asm sub edx, edx
  _asm div ebx
  _asm sub ecx, eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp + eax*2 - 0x26c], ecx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm cmp dword ptr [ebp + eax*2 - 0x26c], 0
  _asm jae L0050d110
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp + eax*2 - 0x26c], 1
L0050d110:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_00511300
  _asm add esp, 4
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm add dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm xor ebx, ebx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_005111e0
  _asm add esp, 4
  _asm sub ebx, eax
  _asm neg ebx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm sub dword ptr [ebp + eax*2 - 0x26c], ebx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 0x32
  _asm jle L0050d1bf
  _asm mov eax, 0x30
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm add dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm jmp L0050d289
L0050d1bf:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 0x1e
  _asm jle L0050d228
  _asm mov eax, 0x30
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm sub eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm add dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm jmp L0050d289
L0050d228:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 0xa
  _asm jle L0050d289
  _asm mov eax, 0x30
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm add dword ptr [ebp + ecx*2 - 0x26c], eax
L0050d289:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x502]
  _asm cmp eax, 8
  _asm jge L0050d30c
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fe]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4fe]
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm add dword ptr [ebp + ecx*2 - 0x26c], eax
L0050d30c:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 4
  _asm jge L0050d35f
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm add dword ptr [ebp + eax*2 - 0x26c], 0x64
L0050d35f:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 0x23
  _asm jge L0050d3dc
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jle L0050d3dc
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm sub dword ptr [ebp + eax*2 - 0x26c], 0x32
L0050d3dc:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm cmp dword ptr [ebp + eax*2 - 0x26c], 0xa
  _asm jae L0050d407
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp + eax*2 - 0x26c], 0xa
L0050d407:
  _asm mov eax, 0xffffffff
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm sub eax, dword ptr [ebp + ecx*2 - 0x26c]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm jmp L0050cfae
L0050d431:
  _asm push 0x511610
  _asm push 6
  _asm movsx eax, word ptr DAT_0066d26a
  _asm push eax
  _asm lea eax, [ebp - 0x26c]
  _asm push eax
  _asm call qsort
  _asm add esp, 0x10
  _asm mov byte ptr [ebp - 8], 0
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050d468
L0050d462:
  _asm inc dword ptr [ebp - 0x180]
L0050d468:
  _asm cmp dword ptr [ebp - 0x180], 0x27
  _asm jge L0050d4d7
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jl L0050d4cf
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L0050d4d2
L0050d4cf:
  _asm inc byte ptr [ebp - 8]
L0050d4d2:
  _asm jmp L0050d462
L0050d4d7:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm mov edi, 0x66d110
  _asm lea esi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066d192
  _asm mov dword ptr [ebp - 0x284], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066d193
  _asm mov dword ptr [ebp - 0x178], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066d194
  _asm mov dword ptr [ebp - 0x10], eax
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066d196
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0xc8], eax
L0050d555:
  _asm cmp dword ptr [ebp - 0xc8], 0x3e8
  _asm jb L0050d5ab
  _asm sub dword ptr [ebp - 0xc8], 0x3e8
  _asm inc dword ptr [ebp - 0x10]
  _asm cmp dword ptr [ebp - 0x10], 0x3c
  _asm jne L0050d5a6
  _asm mov dword ptr [ebp - 0x10], 0
  _asm inc dword ptr [ebp - 0x178]
  _asm cmp dword ptr [ebp - 0x178], 0x3c
  _asm jne L0050d5a6
  _asm mov dword ptr [ebp - 0x178], 0
  _asm inc dword ptr [ebp - 0x284]
L0050d5a6:
  _asm jmp L0050d555
L0050d5ab:
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, dword ptr [ebp - 0x178]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, dword ptr [ebp - 0x10]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm add eax, dword ptr [ebp - 0xc8]
  _asm mov dword ptr [ebp - 0x280], eax
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050d5f9
L0050d5f3:
  _asm inc dword ptr [ebp - 0x180]
L0050d5f9:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x180]
  _asm jle L0050d65d
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm test eax, eax
  _asm jne L0050d658
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm mov byte ptr [ebp - 0xb8], al
  _asm jmp L0050d65d
L0050d658:
  _asm jmp L0050d5f3
L0050d65d:
  _asm push 0x9c
  _asm push 0
  _asm lea eax, [ebp - 0xb4]
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0x288], 0
  _asm jmp L0050d688
L0050d682:
  _asm inc dword ptr [ebp - 0x288]
L0050d688:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x288]
  _asm jle L0050dc72
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm lea eax, [eax + eax*2]
  _asm mov al, byte ptr [ebp + eax*2 - 0x268]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x180], eax
  _asm mov eax, dword ptr [ebp - 0x26c]
  _asm mov ecx, dword ptr [ebp - 0x288]
  _asm lea ecx, [ecx + ecx*2]
  _asm sub eax, dword ptr [ebp + ecx*2 - 0x26c]
  _asm imul eax, dword ptr [ebp - 0x280]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x280]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm add ecx, eax
  _asm mov dword ptr [ebp - 0xcc], ecx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm je L0050dc6d
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x80
  _asm je L0050dc6d
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm je L0050dc6d
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8e
  _asm je L0050dc6d
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L0050dc6d
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ec]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ee]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f0]
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp eax, ecx
  _asm jg L0050d8dd
  _asm movsx eax, word ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x21]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm imul eax, dword ptr [ebp - 0xcc]
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm movsx ecx, word ptr DAT_0066d252
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0xcc], eax
L0050d8dd:
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm add dword ptr [ebp - 0xcc], eax
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0xc8], edx
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov ecx, 0x3c
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x10], edx
  _asm mov ecx, 0x3c
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov ecx, 0x3c
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x178], edx
  _asm mov ecx, 0x3c
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov ecx, 0x3c
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x284], edx
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0xc8], eax
L0050d998:
  _asm cmp dword ptr [ebp - 0xc8], 0x3e8
  _asm jb L0050d9ee
  _asm sub dword ptr [ebp - 0xc8], 0x3e8
  _asm inc dword ptr [ebp - 0x10]
  _asm cmp dword ptr [ebp - 0x10], 0x3c
  _asm jne L0050d9e9
  _asm mov dword ptr [ebp - 0x10], 0
  _asm inc dword ptr [ebp - 0x178]
  _asm cmp dword ptr [ebp - 0x178], 0x3c
  _asm jne L0050d9e9
  _asm mov dword ptr [ebp - 0x178], 0
  _asm inc dword ptr [ebp - 0x284]
L0050d9e9:
  _asm jmp L0050d998
L0050d9ee:
  _asm call rand
  _asm imul eax, dword ptr [ebp - 0x288]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0x10], eax
L0050da08:
  _asm cmp dword ptr [ebp - 0x10], 0x3c
  _asm jl L0050da3e
  _asm sub dword ptr [ebp - 0x10], 0x3c
  _asm inc dword ptr [ebp - 0x178]
  _asm cmp dword ptr [ebp - 0x178], 0x3c
  _asm jne L0050da39
  _asm mov dword ptr [ebp - 0x178], 0
  _asm inc dword ptr [ebp - 0x284]
L0050da39:
  _asm jmp L0050da08
L0050da3e:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 3
  _asm jle L0050dabf
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0050dabf
  _asm inc dword ptr [ebp - 0x178]
  _asm cmp dword ptr [ebp - 0x178], 0x3c
  _asm jl L0050daba
  _asm mov dword ptr [ebp - 0x178], 0
  _asm inc dword ptr [ebp - 0x284]
L0050daba:
  _asm jmp L0050db6a
L0050dabf:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jle L0050db6a
  _asm inc dword ptr [ebp - 0x178]
  _asm cmp dword ptr [ebp - 0x178], 0x3c
  _asm jl L0050db24
  _asm mov dword ptr [ebp - 0x178], 0
  _asm inc dword ptr [ebp - 0x284]
L0050db24:
  _asm inc dword ptr [ebp - 0x178]
  _asm cmp dword ptr [ebp - 0x178], 0x3c
  _asm jl L0050db47
  _asm mov dword ptr [ebp - 0x178], 0
  _asm inc dword ptr [ebp - 0x284]
L0050db47:
  _asm inc dword ptr [ebp - 0x178]
  _asm cmp dword ptr [ebp - 0x178], 0x3c
  _asm jl L0050db6a
  _asm mov dword ptr [ebp - 0x178], 0
  _asm inc dword ptr [ebp - 0x284]
L0050db6a:
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ea], ax
  _asm mov eax, dword ptr [ebp - 0x178]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ec], ax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ee], ax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4f0], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov dword ptr [ebp + ecx*4 - 0xb4], eax
  _asm mov al, byte ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x21], al
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 6], 0x96
L0050dc6d:
  _asm jmp L0050d682
L0050dc72:
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add eax, 6
  _asm mov dword ptr [ebp - 0x288], eax
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0xb8]
  _asm test eax, eax
  _asm je L0050dcb6
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add eax, 5
  _asm mov dword ptr [ebp - 0x288], eax
L0050dcb6:
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050dccb
L0050dcc5:
  _asm inc dword ptr [ebp - 0x180]
L0050dccb:
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm cmp dword ptr [ebp - 0x180], eax
  _asm jge L0050dd33
L0050dcdd:
  _asm call rand
  _asm movsx ecx, word ptr DAT_0066d26a
  _asm imul eax, ecx
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov dword ptr [ebp + ecx*4 - 0x168], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x168]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm cmp eax, 0xe
  _asm je L0050dcdd
  _asm jmp L0050dcc5
L0050dd33:
  _asm mov dword ptr [ebp - 0xc4], 0
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050dd52
L0050dd4c:
  _asm inc dword ptr [ebp - 0x180]
L0050dd52:
  _asm cmp dword ptr [ebp - 0x180], 0x27
  _asm jge L0050e137
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp dword ptr [ebp + eax*4 - 0xb4], ecx
  _asm jl L0050dd7e
  _asm jmp L0050dd4c
L0050dd7e:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L0050ddab
  _asm jmp L0050dd4c
L0050ddab:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8e
  _asm jne L0050ddd8
  _asm jmp L0050dd4c
L0050ddd8:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov dword ptr [ebp - 0x17c], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x270], eax
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f98a]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jle L0050e047
  _asm mov eax, 0x55d4a80
  _asm mov ecx, dword ptr [ebp - 0x17c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f98a]
  _asm and ecx, 0xff
  _asm mov edx, ecx
  _asm shl ecx, 6
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 6
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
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
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm cmp dword ptr [eax*4 + 0x69f4ec], ecx
  _asm jb L0050df04
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0xc4]
  _asm mov dword ptr [ebp + ecx*4 - 0x168], eax
  _asm inc dword ptr [ebp - 0xc4]
  _asm jmp L0050e047
L0050df04:
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0050df79
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f62c]
  _asm and eax, 0xffff
  _asm cmp eax, 0x32
  _asm jge L0050df79
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0xc4]
  _asm mov dword ptr [ebp + ecx*4 - 0x168], eax
  _asm inc dword ptr [ebp - 0xc4]
  _asm jmp L0050e047
L0050df79:
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0050dfee
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f62a]
  _asm and eax, 0xffff
  _asm cmp eax, 0x32
  _asm jge L0050dfee
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0xc4]
  _asm mov dword ptr [ebp + ecx*4 - 0x168], eax
  _asm inc dword ptr [ebp - 0xc4]
  _asm jmp L0050e047
L0050dfee:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb57]
  _asm and eax, 0xff
  _asm cmp eax, 0xa
  _asm jl L0050e047
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0xc4]
  _asm mov dword ptr [ebp + ecx*4 - 0x168], eax
  _asm inc dword ptr [ebp - 0xc4]
L0050e047:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_0051f8a0
  _asm add esp, 4
  _asm movsx eax, al
  _asm cmp eax, 1
  _asm jne L0050e080
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0xc4]
  _asm mov dword ptr [ebp + ecx*4 - 0x168], eax
  _asm inc dword ptr [ebp - 0xc4]
  _asm jmp L0050e132
L0050e080:
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x270]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm add eax, 0x6b4780
  _asm add eax, 0x2e
  _asm mov dword ptr [ebp - 0xc0], eax
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L0050e0ba
L0050e0b7:
  _asm inc dword ptr [ebp - 4]
L0050e0ba:
  _asm cmp dword ptr [ebp - 4], 0x13
  _asm jge L0050e132
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x270]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm push eax
  _asm call FUN_005115b0
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0050e126
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm movsx eax, word ptr [eax]
  _asm test eax, eax
  _asm jne L0050e11a
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0xc4]
  _asm mov dword ptr [ebp + ecx*4 - 0x168], eax
  _asm inc dword ptr [ebp - 0xc4]
  _asm jmp L0050e132
  _asm jmp L0050e121
L0050e11a:
  _asm add dword ptr [ebp - 0xc0], 2
L0050e121:
  _asm jmp L0050e12d
L0050e126:
  _asm add dword ptr [ebp - 0xc0], 2
L0050e12d:
  _asm jmp L0050e0b7
L0050e132:
  _asm jmp L0050dd4c
L0050e137:
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 8]
  _asm sub eax, dword ptr [ebp - 0x288]
  _asm cmp eax, 8
  _asm jle L0050e538
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050e160
L0050e15a:
  _asm inc dword ptr [ebp - 0x180]
L0050e160:
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm cmp dword ptr [ebp - 0x180], eax
  _asm jge L0050e538
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x168]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm cmp dword ptr [ebp - 0x10], 0
  _asm jge L0050e191
  _asm jmp L0050e15a
L0050e191:
  _asm cmp dword ptr [ebp - 0x10], 0x27
  _asm jl L0050e1a0
  _asm jmp L0050e15a
L0050e1a0:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp eax, ecx
  _asm jl L0050e533
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x96
  _asm jne L0050e533
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8e
  _asm je L0050e533
  _asm movsx eax, word ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm sub eax, dword ptr [ebp + ecx*4 - 0xb4]
  _asm mov dword ptr [ebp - 0x170], eax
  _asm cmp dword ptr [ebp - 0x170], 2
  _asm jle L0050e256
  _asm call rand
  _asm imul eax, dword ptr [ebp - 0x170]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm inc eax
  _asm mov dword ptr [ebp - 0x170], eax
L0050e256:
  _asm cmp dword ptr [ebp - 0x170], 1
  _asm jge L0050e26d
  _asm mov dword ptr [ebp - 0x170], 1
L0050e26d:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm sub eax, dword ptr [ebp - 0x170]
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x21], al
  _asm cmp dword ptr [ebp - 0x170], 4
  _asm jge L0050e354
  _asm call rand
  _asm shl eax, 4
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm mov byte ptr [ecx + 0x647460], al
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm test eax, eax
  _asm je L0050e32e
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm cmp eax, 0xd
  _asm je L0050e32e
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm cmp eax, 0xe
  _asm je L0050e32e
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm cmp eax, 0x47
  _asm je L0050e32e
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm cmp eax, 0x10
  _asm jne L0050e338
L0050e32e:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov byte ptr [eax + 0x647460], 0xa
L0050e338:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 6], 0x82
L0050e354:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ec]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ee]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f0]
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm mov dword ptr [ebp - 0x27c], eax
  _asm xor eax, eax
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066d18d
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm xor edx, edx
  _asm mov dl, byte ptr DAT_0066d18e
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm xor edx, edx
  _asm mov dx, word ptr DAT_0066d190
  _asm lea ecx, [edx + ecx*8]
  _asm imul ecx, dword ptr [ebp - 0x170]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xcc], eax
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f0], dx
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ee], dx
  _asm mov ecx, 0xea60
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ec], dx
  _asm mov ecx, 0x36ee80
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ea], dx
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm cmp eax, 1
  _asm jle L0050e530
L0050e530:
  _asm dec byte ptr [ebp - 8]
L0050e533:
  _asm jmp L0050e15a
L0050e538:
  _asm mov dword ptr [ebp - 0x288], 0
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050e557
L0050e551:
  _asm inc dword ptr [ebp - 0x180]
L0050e557:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x180]
  _asm jle L0050e6a7
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x1a], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp eax, ecx
  _asm jne L0050e6a2
  _asm mov al, byte ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0x288]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov byte ptr [ebp + ecx*2 - 0x268], al
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ec]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ee]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f0]
  _asm lea eax, [ecx + eax*8]
  _asm mov ecx, dword ptr [ebp - 0x288]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm inc dword ptr [ebp - 0x288]
L0050e6a2:
  _asm jmp L0050e551
L0050e6a7:
  _asm mov al, byte ptr [ebp - 0x288]
  _asm mov byte ptr [ebp - 8], al
  _asm push 0x511610
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm push eax
  _asm lea eax, [ebp - 0x26c]
  _asm push eax
  _asm call qsort
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050e6e2
L0050e6dc:
  _asm inc dword ptr [ebp - 0x180]
L0050e6e2:
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm cmp dword ptr [ebp - 0x180], eax
  _asm jge L0050e72c
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov cl, byte ptr [ebp + ecx*2 - 0x268]
  _asm and ecx, 0xff
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
  _asm jmp L0050e6dc
L0050e72c:
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0xb8]
  _asm test eax, eax
  _asm jne L0050e74f
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x268]
  _asm mov dword ptr [ebp - 0x180], eax
  _asm jmp L0050e77e
L0050e74f:
  _asm movsx eax, word ptr DAT_0064745c
  _asm cmp eax, -1
  _asm jne L0050e771
  _asm movsx eax, word ptr DAT_0066d200
  _asm mov dword ptr [ebp - 0x180], eax
  _asm jmp L0050e77e
L0050e771:
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov dword ptr [ebp - 0x180], eax
L0050e77e:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ec]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ee]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f0]
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0x278], eax
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 8]
  _asm movsx ecx, word ptr DAT_0066d26a
  _asm cmp eax, ecx
  _asm je L0050eb35
  _asm mov dword ptr [ebp - 0x288], 0
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050e859
L0050e853:
  _asm inc dword ptr [ebp - 0x180]
L0050e859:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x180]
  _asm jle L0050e8f4
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp eax, ecx
  _asm je L0050e8ef
  _asm mov al, byte ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0x288]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov byte ptr [ebp + ecx*2 - 0x268], al
  _asm movsx eax, word ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x21]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x288]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm inc dword ptr [ebp - 0x288]
L0050e8ef:
  _asm jmp L0050e853
L0050e8f4:
  _asm push 0x511610
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm push eax
  _asm lea eax, [ebp - 0x26c]
  _asm push eax
  _asm call qsort
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xc], 0
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov dword ptr [ebp - 0xc4], eax
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050e936
L0050e930:
  _asm inc dword ptr [ebp - 0x180]
L0050e936:
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm cmp dword ptr [ebp - 0x180], eax
  _asm jge L0050ead1
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov dword ptr [ebp - 0xc4], eax
  _asm jmp L0050e95f
L0050e959:
  _asm inc dword ptr [ebp - 0xc4]
L0050e95f:
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm cmp dword ptr [ebp - 0x288], eax
  _asm jle L0050ea8d
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x21]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm jne L0050ea83
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, 0x8000
  _asm mov ecx, dword ptr [ebp - 0xc4]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ea]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov edx, dword ptr [ebp - 0xc4]
  _asm mov ebx, edx
  _asm shl edx, 9
  _asm add edx, ebx
  _asm add edx, ebx
  _asm lea edx, [edx + edx*2]
  _asm mov ebx, dword ptr DAT_00638ba8
  _asm movsx edx, word ptr [edx + ebx + 0x4ec]
  _asm add ecx, edx
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov edx, dword ptr [ebp - 0xc4]
  _asm mov ebx, edx
  _asm shl edx, 9
  _asm add edx, ebx
  _asm add edx, ebx
  _asm lea edx, [edx + edx*2]
  _asm mov ebx, dword ptr DAT_00638ba8
  _asm movsx edx, word ptr [edx + ebx + 0x4ee]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov edx, dword ptr [ebp - 0xc4]
  _asm mov ebx, edx
  _asm shl edx, 9
  _asm add edx, ebx
  _asm add edx, ebx
  _asm lea edx, [edx + edx*2]
  _asm mov ebx, dword ptr DAT_00638ba8
  _asm movsx edx, word ptr [edx + ebx + 0x4f0]
  _asm lea ecx, [edx + ecx*8]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*2 - 0x26c], eax
  _asm jmp L0050ea88
L0050ea83:
  _asm jmp L0050ea8d
L0050ea88:
  _asm jmp L0050e959
L0050ea8d:
  _asm dec dword ptr [ebp - 0xc4]
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm cmp dword ptr [ebp - 0xc], eax
  _asm je L0050eacc
  _asm push 0x511610
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm sub eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ebp + eax*2 - 0x26c]
  _asm push eax
  _asm call qsort
  _asm add esp, 0x10
L0050eacc:
  _asm jmp L0050e930
L0050ead1:
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050eae6
L0050eae0:
  _asm inc dword ptr [ebp - 0x180]
L0050eae6:
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm cmp dword ptr [ebp - 0x180], eax
  _asm jge L0050eb35
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 8]
  _asm add eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov cl, byte ptr [ebp + ecx*2 - 0x268]
  _asm and ecx, 0xff
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
  _asm jmp L0050eae0
L0050eb35:
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050eb4a
L0050eb44:
  _asm inc dword ptr [ebp - 0x180]
L0050eb4a:
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm cmp dword ptr [ebp - 0x180], eax
  _asm jge L0050ec33
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm test eax, eax
  _asm jne L0050ec2e
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ec]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ee]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f0]
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0x278], eax
  _asm jmp L0050ec33
L0050ec2e:
  _asm jmp L0050eb44
L0050ec33:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066d18d
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066d18e
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm xor ecx, ecx
  _asm mov cx, word ptr DAT_0066d190
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0x274], eax
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050ec7d
L0050ec77:
  _asm inc dword ptr [ebp - 0x180]
L0050ec7d:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x180]
  _asm jle L0050f12d
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp eax, ecx
  _asm jne L0050f128
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x96
  _asm jne L0050f128
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ec]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4ee]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f0]
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm cmp dword ptr [ebp - 0x278], eax
  _asm jae L0050ef04
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jle L0050ee46
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, 4
  _asm jge L0050ee46
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm sub eax, 2
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x21], al
L0050ee46:
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub eax, dword ptr [ebp - 0x278]
  _asm mov dword ptr [ebp - 0xc8], eax
L0050ee58:
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm cmp dword ptr [ebp - 0x274], eax
  _asm jae L0050eeff
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x21]
  _asm xor eax, eax
  _asm sub eax, dword ptr [ebp - 0x274]
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc8], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jge L0050eec5
  _asm jmp L0050eeff
L0050eec5:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp eax, ecx
  _asm jl L0050eefa
  _asm jmp L0050eeff
L0050eefa:
  _asm jmp L0050ee58
L0050eeff:
  _asm jmp L0050f051
L0050ef04:
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm cmp dword ptr [ebp - 0x278], eax
  _asm je L0050f051
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 4
  _asm jl L0050ef98
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm sub eax, 2
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x21], al
L0050ef98:
  _asm mov eax, dword ptr [ebp - 0x278]
  _asm sub eax, dword ptr [ebp - 0xcc]
  _asm mov dword ptr [ebp - 0xc8], eax
L0050efaa:
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm cmp dword ptr [ebp - 0x274], eax
  _asm jae L0050f051
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x21]
  _asm xor eax, eax
  _asm sub eax, dword ptr [ebp - 0x274]
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc8], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jge L0050f017
  _asm jmp L0050f051
L0050f017:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_0066d252
  _asm cmp eax, ecx
  _asm jl L0050f04c
  _asm jmp L0050f051
L0050f04c:
  _asm jmp L0050efaa
L0050f051:
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f0], dx
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ee], dx
  _asm mov ecx, 0xea60
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ec], dx
  _asm mov ecx, 0x36ee80
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ea], dx
L0050f128:
  _asm jmp L0050ec77
L0050f12d:
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050f142
L0050f13c:
  _asm inc dword ptr [ebp - 0x180]
L0050f142:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x180]
  _asm jle L0050f2c8
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ea]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651256], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ec]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651258], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ee]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125a], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f0]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125c], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651254], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651250], ax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651252], ax
  _asm jmp L0050f13c
L0050f2c8:
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0050f2dd
L0050f2d7:
  _asm inc dword ptr [ebp - 0x180]
L0050f2dd:
  _asm cmp dword ptr [ebp - 0x180], 0x27
  _asm jge L0050f5e6
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jl L0050f344
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L0050f5e1
L0050f344:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ee]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm push 0x69cbb0
  _asm call FUN_00522da0
  _asm add esp, 0x1c
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L0050f40d
L0050f40a:
  _asm inc dword ptr [ebp - 4]
L0050f40d:
  _asm cmp dword ptr [ebp - 4], 0x13
  _asm jge L0050f5e1
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm push eax
  _asm call FUN_005115b0
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0050f5dc
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0050f5dc
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x24]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm lea eax, [eax + ecx*2]
  _asm add eax, 0x6b4780
  _asm add eax, 0x2e
  _asm mov dword ptr [ebp - 0xc0], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm sub eax, dword ptr [ebp + ecx*4 - 0xb4]
  _asm mov dword ptr [ebp - 0x174], eax
  _asm cmp dword ptr [ebp - 4], 7
  _asm jg L0050f582
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm movsx ebx, word ptr [eax]
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov ecx, dword ptr [ebp - 0x174]
  _asm add ecx, eax
  _asm sub ebx, ecx
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm mov word ptr [eax], bx
  _asm jmp L0050f5c0
L0050f582:
  _asm cmp dword ptr [ebp - 4], 0xb
  _asm jl L0050f5c0
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm movsx ebx, word ptr [eax]
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov ecx, eax
  _asm mov eax, dword ptr [ebp - 0x174]
  _asm cdq
  _asm sub eax, edx
  _asm sar eax, 1
  _asm add ecx, eax
  _asm sub ebx, ecx
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm mov word ptr [eax], bx
L0050f5c0:
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm movsx eax, word ptr [eax]
  _asm test eax, eax
  _asm jge L0050f5dc
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm mov word ptr [eax], 0
L0050f5dc:
  _asm jmp L0050f40a
L0050f5e1:
  _asm jmp L0050f2d7
L0050f5e6:
  _asm call FUN_00521730
L0050f5eb:
  ;
}
