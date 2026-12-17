// MATCH: exact
// Oracle function at virtual address 0x00478860. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00403d00();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_00411bf0();
int FUN_00475ec0();
int FUN_00476390();
int sprintf();
int strcpy();

int FUN_00478860()
{
  unsigned char local_pad[268];

  _asm push 0x14
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_0069c998
  _asm mov eax, dword ptr [eax*4 + 0x71e6f8]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_00411bf0
  _asm add esp, 4
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x17ed
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6dace0
  _asm push 4
  _asm push 0x32
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 0xa
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm push 6
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c998
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jne L0047897e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm jmp L004789ec
L0047897e:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c998
  _asm mov ebx, 0xa
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm cdq
  _asm idiv ebx
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L004789ec:
  _asm push 0
  _asm push 0x52
  _asm push 0x28
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm push 0
  _asm push 0xe1
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm push 0
  _asm push 0x6e
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xe4], 0
  _asm jmp L00478a9a
L00478a94:
  _asm inc dword ptr [ebp - 0xe4]
L00478a9a:
  _asm cmp dword ptr [ebp - 0xe4], 3
  _asm jge L00478b9a
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm call FUN_00475ec0
  _asm add esp, 0xc
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm add eax, 0x26bf
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x82
  _asm push eax
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c998
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jne L00478b95
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23a5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x83
  _asm push eax
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
L00478b95:
  _asm jmp L00478a94
L00478b9a:
  _asm mov dword ptr [ebp - 0xd4], 0x82
  _asm mov dword ptr [ebp - 0xd8], 0xf2
  _asm mov dword ptr [ebp - 0xe4], 0
  _asm jmp L00478bca
L00478bbd:
  _asm inc dword ptr [ebp - 0xe4]
  _asm add dword ptr [ebp - 0xd8], 0x14
L00478bca:
  _asm cmp dword ptr [ebp - 0xe4], 3
  _asm jge L00478e4c
  _asm mov dword ptr [ebp - 0xd4], 0x82
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm add eax, 0x26bf
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 2
  _asm push eax
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm shl ecx, 2
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 0xe4]
  _asm mov eax, dword ptr [eax + ecx*4 + 0x69f0c6]
  _asm mov dword ptr [ebp - 4], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm shl ecx, 2
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 0xe4]
  _asm mov eax, dword ptr [eax + ecx*4 + 0x69f05a]
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm cmp dword ptr [ebp - 4], 0
  _asm jne L00478cb9
  _asm mov dword ptr [ebp - 0xe0], 0
  _asm jmp L00478cd3
L00478cb9:
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 4]
  _asm mov dword ptr [ebp - 0xe0], eax
L00478cd3:
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm cmp eax, 0x64
  _asm jb L00478ce7
  _asm mov eax, 0x64
L00478ce7:
  _asm mov dword ptr [ebp - 0xe0], eax
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm jne L00478d44
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 2
  _asm push eax
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00478db0
L00478d44:
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm ja L00478d9b
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 2
  _asm push eax
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00478db0
L00478d9b:
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0xe0], eax
L00478db0:
  _asm mov dword ptr [ebp - 0xdc], 0
  _asm jmp L00478dc5
L00478dbf:
  _asm inc dword ptr [ebp - 0xdc]
L00478dc5:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm cmp dword ptr [ebp - 0xe0], eax
  _asm jle L00478e47
  _asm test byte ptr [ebp - 0xdc], 1
  _asm je L00478e18
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm inc eax
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm add dword ptr [ebp - 0xd4], 0x14
  _asm jmp L00478e42
L00478e18:
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm add eax, 4
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
L00478e42:
  _asm jmp L00478dbf
L00478e47:
  _asm jmp L00478bbd
L00478e4c:
  _asm push 0
  _asm push 0
  _asm call FUN_00476390
  _asm add esp, 8
  _asm push 0
  _asm push 1
  _asm call FUN_00476390
  _asm add esp, 8
  _asm push 0
  _asm push 2
  _asm call FUN_00476390
  _asm add esp, 8
L00478e70:
  ;
}
