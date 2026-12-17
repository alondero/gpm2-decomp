// MATCH: exact
// Oracle function at virtual address 0x00530fa0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006b1fac;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004087b0();
int FUN_0040bd30();
int FUN_0044d6a0();
int FUN_004aa220();
int FUN_004aae80();
int sprintf();

int FUN_00530fa0()
{
  unsigned char local_pad[280];

  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 0xec], eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov dword ptr [ebp - 0xe4], eax
  _asm mov dword ptr [ebp - 0xdc], 0
  _asm mov dword ptr [ebp - 4], 0x32
  _asm mov dword ptr [ebp - 8], 0x9b
  _asm mov dword ptr [ebp - 0xc], 0xdc
  _asm mov dword ptr [ebp - 0xd8], 0x122
  _asm call FUN_004aa220
  _asm call FUN_004aae80
  _asm push 0x1cc
  _asm push 0x280
  _asm push 0
  _asm push 0
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L00531510
  _asm push 0x5e
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26ce
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm push 6
  _asm push 0x32
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26cf
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm push 0
  _asm push 0x46
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26d0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm push 0
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26d1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26d2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm push 0
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26d3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 0
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xe8], 0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xe0], eax
  _asm movsx eax, word ptr DAT_006b1fac
  _asm sub eax, dword ptr [ebp - 0xe0]
  _asm mov word ptr DAT_006b1fac, ax
  _asm add dword ptr [ebp - 0xec], 8
  _asm add dword ptr [ebp - 0xec], 8
  _asm mov dword ptr [ebp - 0xf4], 0
  _asm jmp L005311e8
L005311e2:
  _asm inc dword ptr [ebp - 0xf4]
L005311e8:
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm cmp dword ptr [ebp - 0xf4], eax
  _asm jge L005313de
  _asm cmp dword ptr [ebp - 0xf4], 0x10
  _asm jge L005313d9
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm shl eax, 4
  _asm add eax, 0x8a
  _asm mov dword ptr [ebp - 0xf0], eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 3]
  _asm mov byte ptr DAT_006dd4f8, al
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 1]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb30]
  _asm and eax, 0xff
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x69e0f0
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jl L005312cd
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm cmp eax, 3
  _asm jle L00531316
L005312cd:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26d4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x110], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x110]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00531372
L00531316:
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x71c7d0
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00531372:
  _asm add dword ptr [ebp - 0xec], 8
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x71c7e0
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xec], 8
L005313d9:
  _asm jmp L005311e2
L005313de:
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm mov dword ptr [ebp - 0xec], eax
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2670
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x114], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm add eax, 0x20
  _asm push eax
  _asm push 0x32
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xec], 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26d5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x118], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm add eax, 0x30
  _asm push eax
  _asm push 0x32
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0x1cc
  _asm push 0x280
  _asm push 0
  _asm push 0
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00531510:
  ;
}
