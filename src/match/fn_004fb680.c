// MATCH: exact
// Oracle function at virtual address 0x004fb680. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00407d40();
int FUN_004087b0();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_00414540();
int FUN_004654a0();
int sprintf();
int strcpy();

int FUN_004fb680()
{
  unsigned char local_pad[284];

  _asm mov dword ptr [ebp - 0x10], 0x6e
  _asm mov dword ptr [ebp - 4], 0x32
  _asm mov dword ptr [ebp - 8], 0x4b
  _asm mov dword ptr [ebp - 0xdc], 0xb9
  _asm mov dword ptr [ebp - 0xe0], 0xff
  _asm mov dword ptr [ebp - 0xe4], 0x145
  _asm push 0x5b
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm call FUN_004654a0
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2321
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm push 4
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 0xa
  _asm mov dword ptr [ebp - 0xf4], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x272c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm push 6
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x10], 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x272d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x272e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x272f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2730
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x110], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x110]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2731
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x114], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x10], 0x14
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0xf8], 0
  _asm jmp L004fb8c3
L004fb8bd:
  _asm inc dword ptr [ebp - 0xf8]
L004fb8c3:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, word ptr [eax*4 + 0x69f966]
  _asm cmp eax, dword ptr [ebp - 0xf8]
  _asm jle L004fbbe4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xf8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm shl ecx, 2
  _asm lea eax, [ecx + eax*4]
  _asm add eax, 0x69eb30
  _asm add eax, 0xbc6
  _asm mov dword ptr [ebp - 0xf0], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm add eax, 2
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov ax, word ptr [eax + 0x2a]
  _asm and eax, 0xffff
  _asm test eax, eax
  _asm je L004fb9b3
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax + 0x12]
  _asm cmp eax, 0x270f
  _asm jne L004fba13
L004fb9b3:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x272b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x118], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm push eax
  _asm lea eax, [ebp - 0xd8]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm lea eax, [ebp - 0xd8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x10], 0x10
  _asm jmp L004fbbdb
L004fba13:
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax + 0x16]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax + 0x12]
  _asm push eax
  _asm push 0x71b618
  _asm lea eax, [ebp - 0xd8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm lea eax, [ebp - 0xd8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm add eax, 0x1a
  _asm mov dword ptr [ebp - 0xec], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, word ptr [eax*4 + 0x69f966]
  _asm dec eax
  _asm cmp eax, dword ptr [ebp - 0xf8]
  _asm jne L004fbb30
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov al, byte ptr [eax + 0xc]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax]
  _asm push eax
  _asm call FUN_00414540
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_00713cf0
  _asm push eax
  _asm push 0x40
  _asm push 0x40
  _asm push 0x20
  _asm push 0x21f
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm push 0x2d
  _asm mov ebx, 0x212
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm movsx eax, word ptr [eax]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004fbb3a
L004fbb30:
  _asm mov dword ptr [ebp - 0xe8], 1
L004fbb3a:
  _asm mov dword ptr [ebp - 0xc], 0
  _asm jmp L004fbb49
L004fbb46:
  _asm inc dword ptr [ebp - 0xc]
L004fbb49:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm cmp dword ptr [ebp - 0xe8], eax
  _asm jle L004fbbdb
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov ax, word ptr [eax]
  _asm and eax, 0xffff
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x11c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm movsx eax, word ptr [eax + 2]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm push eax
  _asm lea eax, [ebp - 0xd8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm lea eax, [ebp - 0xd8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xec], 4
  _asm add dword ptr [ebp - 0x10], 0x10
  _asm jmp L004fbb46
L004fbbdb:
  _asm add dword ptr [ebp - 0x10], 2
  _asm jmp L004fb8bd
L004fbbe4:
  ;
}
