// MATCH: exact
// Oracle function at virtual address 0x005309c0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645dda;
extern int DAT_006b1fac;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7350;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004087b0();
int FUN_004091c0();
int FUN_0044d6a0();
int FUN_004a9d50();
int FUN_00507e90();
int FUN_00509e50();
int sprintf();
int strcpy();

int FUN_005309c0()
{
  unsigned char local_pad[240];

  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm call FUN_00507e90
  _asm call FUN_004a9d50
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 2]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L00530a84
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2670
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0
  _asm push 0x178
  _asm push 8
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00530a84:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm mov eax, dword ptr DAT_006f7350
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm push 0x176
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 1]
  _asm and eax, 0xff
  _asm add eax, 0x4e
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 1]
  _asm and eax, 0xff
  _asm add eax, 0x267b
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6dace0
  _asm push 0
  _asm push 0x178
  _asm push 0x159
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm mov word ptr DAT_006b1fac, ax
  _asm mov dword ptr [ebp - 0xe0], 0
  _asm jmp L00530b3c
L00530b36:
  _asm inc dword ptr [ebp - 0xe0]
L00530b3c:
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm cmp dword ptr [ebp - 0xcc], eax
  _asm jle L00530ea1
  _asm add dword ptr [ebp - 0xd4], 8
  _asm cmp dword ptr [ebp - 0xe0], 0xd
  _asm jl L00530b71
  _asm mov dword ptr [ebp - 0xd8], 0x144
  _asm jmp L00530b7b
L00530b71:
  _asm mov dword ptr [ebp - 0xd8], 7
L00530b7b:
  _asm cmp dword ptr [ebp - 0xe0], 0xd
  _asm jl L00530b9f
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm sub eax, 0xd
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0xec], eax
  _asm jmp L00530bae
L00530b9f:
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0xec], eax
L00530bae:
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm add eax, 0x98
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 6]
  _asm cmp eax, 0x270f
  _asm jne L00530bed
  _asm push 0x71c7a8
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L00530c09
L00530bed:
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm inc eax
  _asm push eax
  _asm push 0x71c7ac
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L00530c09:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 3]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b1cb2], ax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 3]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L00530c8f
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 1]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L00530c83
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm jmp L00530c8a
L00530c83:
  _asm mov byte ptr DAT_006dd4f8, 0xb
L00530c8a:
  _asm jmp L00530c96
L00530c8f:
  _asm mov byte ptr DAT_006dd4f8, 0x64
L00530c96:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 0x16
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 0x8a
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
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
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 6]
  _asm cmp eax, 0x270f
  _asm jne L00530d68
  _asm push 0x71c7b4
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L00530da5
L00530d68:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x71c7c0
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L00530da5:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b1ca2], ax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 1]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b1ca4], ax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b1ca8], ax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b1caa], ax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 6]
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b1cac], ax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 2]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b1ca0], ax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 0xe0
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00530b36
L00530ea1:
  _asm push 0x1cc
  _asm push 0x280
  _asm push 0
  _asm push 0
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 2]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L00530f93
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 3]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L00530f71
  _asm add dword ptr [ebp - 0xd4], 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b10
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 5]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 4]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
L00530f71:
  _asm mov al, byte ptr [ebp - 0xcc]
  _asm mov byte ptr DAT_006b1fac, al
  _asm mov al, byte ptr DAT_006b1fac
  _asm mov byte ptr DAT_00645dda, al
  _asm push 0x7f00
  _asm call FUN_00509e50
  _asm add esp, 4
L00530f93:
  ;
}
