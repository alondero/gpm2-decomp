// MATCH: exact
// Oracle function at virtual address 0x004dcd80. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c99c;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00427c40();
int sprintf();

int FUN_004dcd80()
{
  unsigned char local_pad[272];

  _asm mov dword ptr [ebp - 0xd0], 0x8c
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*4]
  _asm mov eax, dword ptr [eax + ecx*2 + 0x5beb92]
  _asm mov dword ptr [ebp - 0x110], eax
  _asm jmp L004dd2bc
L004dcdca:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1018
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd8], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x238d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xdc], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22ad
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6dace0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*4]
  _asm mov eax, dword ptr [eax + ecx*2 + 0x5beb96]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x6dfa30
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xd0], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 4], eax
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0xa18
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x57
  _asm push 0x78
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004dd2e8
L004dcf58:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1018
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6dace0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*4]
  _asm mov eax, dword ptr [eax + ecx*2 + 0x5beb96]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x6dfa30
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 4], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22ab
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xd0], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22ac
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0xa18
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22a2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x57
  _asm push 0x78
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004dd2e8
L004dd127:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1018
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1019
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm sub eax, 0x10
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xd0], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x101a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xd0], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x101b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x108]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb50]
  _asm and eax, 0xff
  _asm mov eax, dword ptr [eax*4 + 0x71e648]
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x101c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x57
  _asm push 0x78
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004dd2e8
  _asm jmp L004dd2e8
L004dd2bc:
  _asm cmp dword ptr [ebp - 0x110], 0
  _asm je L004dcf58
  _asm cmp dword ptr [ebp - 0x110], 1
  _asm je L004dd127
  _asm cmp dword ptr [ebp - 0x110], 2
  _asm je L004dcdca
  _asm jmp L004dd2e8
L004dd2e8:
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm add eax, 0x20
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm call FUN_00427c40
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm add eax, 0x32
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004dd32f:
  ;
}
