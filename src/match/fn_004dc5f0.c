// MATCH: exact
// Oracle function at virtual address 0x004dc5f0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c99c;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00427c40();
int FUN_00477ad0();
int FUN_004a63f0();
int FUN_004a6420();
int sprintf();

int FUN_004dc5f0()
{
  unsigned char local_pad[292];

  _asm mov dword ptr [ebp - 0xcc], 0x7c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfe8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm lea eax, [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb31]
  _asm and eax, 0xff
  _asm mov eax, dword ptr [eax*4 + 0x71d168]
  _asm push eax
  _asm call FUN_00477ad0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb92]
  _asm mov dword ptr [ebp - 0x124], eax
  _asm jmp L004dcd0b
L004dc6cc:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x229e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f4f8], 0x20
  _asm jae L004dc7bf
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x229f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb96]
  _asm push eax
  _asm push 0x71a8a0
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004dc852
L004dc7bf:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb96]
  _asm push eax
  _asm push 0x71a8a4
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004dc852:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beba2]
  _asm push eax
  _asm push 0x71a8a8
  _asm call FUN_004a6420
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb9e]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb9a]
  _asm push eax
  _asm push 0x71a8ac
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa18
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd0], 0x6dace0
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x22a2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6e8a00
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x57
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004dcd2a
L004dc9c6:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm cmp dword ptr [eax*4 + 0x69f4f8], 0
  _asm jbe L004dcbac
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x110], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb96]
  _asm push eax
  _asm push 0x71a8b0
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x110]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x114], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb9e]
  _asm push eax
  _asm push 0x71a8b4
  _asm call FUN_004a6420
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beba2]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb9a]
  _asm push eax
  _asm push 0x71a8b8
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004dcc85
L004dcbac:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x118], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb96]
  _asm push eax
  _asm push 0x71a8bc
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xcc], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x11c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004dcc85:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa18
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd0], 0x6dace0
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x22a2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x120], 0x6e8a00
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x120]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x57
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004dcd2a
  _asm jmp L004dcd2a
L004dcd0b:
  _asm cmp dword ptr [ebp - 0x124], 0x14
  _asm je L004dc6cc
  _asm cmp dword ptr [ebp - 0x124], 0x15
  _asm je L004dc9c6
  _asm jmp L004dcd2a
L004dcd2a:
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm add eax, 0x20
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_00427c40
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm add eax, 0x32
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004dcd71:
  ;
}
