// MATCH: exact
// Oracle function at virtual address 0x004db4b0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c99c;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004087b0();
int FUN_00427c40();
int FUN_00441650();
int FUN_004417d0();
int sprintf();

int FUN_004db4b0()
{
  unsigned char local_pad[264];

  _asm mov dword ptr [ebp - 0xdc], 0x69
  _asm mov dword ptr [ebp - 0xe8], 0
  _asm mov dword ptr [ebp - 0xe4], 0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfd2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfd3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm push 0
  _asm push 0x57
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xdc], 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfd4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfd5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm add dword ptr [ebp - 0xdc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfd6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm add dword ptr [ebp - 0xdc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm push 0x78
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov dword ptr [ebp - 0xd8], 0
  _asm jmp L004db66d
L004db667:
  _asm inc dword ptr [ebp - 0xd8]
L004db66d:
  _asm cmp dword ptr [ebp - 0xd8], 3
  _asm jge L004db899
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov ecx, eax
  _asm shl eax, 7
  _asm add eax, ecx
  _asm add eax, ecx
  _asm add eax, 0x78
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm mov dword ptr [ebp - 0xe0], 0
  _asm cmp dword ptr [ebp - 0xd8], 2
  _asm jne L004db6d0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004db876
L004db6d0:
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm push 0x71a890
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xdc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xdc], 3
  _asm mov dword ptr [ebp - 0xd4], 0
  _asm jmp L004db744
L004db73e:
  _asm inc dword ptr [ebp - 0xd4]
L004db744:
  _asm cmp dword ptr [ebp - 0xd4], 0x11
  _asm jge L004db7db
  _asm cmp dword ptr [ebp - 0xe0], 3
  _asm jge L004db7db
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
  _asm lea eax, [eax + ecx*2]
  _asm mov edx, dword ptr [ebp - 0xd8]
  _asm mov ebx, 1
  _asm mov cl, byte ptr [ebp - 0xd4]
  _asm shl ebx, cl
  _asm test dword ptr [eax + edx*4 + 0x5beb92], ebx
  _asm je L004db7d6
  _asm add dword ptr [ebp - 0xdc], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm inc dword ptr [ebp - 0xe0]
L004db7d6:
  _asm jmp L004db73e
L004db7db:
  _asm cmp dword ptr [ebp - 0xe0], 3
  _asm jl L004db7f2
  _asm mov dword ptr [ebp - 0xe4], 1
L004db7f2:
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
  _asm lea eax, [eax + ecx*2]
  _asm mov ecx, dword ptr [ebp - 0xd8]
  _asm cmp dword ptr [eax + ecx*4 + 0x5beb92], 0
  _asm jne L004db876
  _asm add dword ptr [ebp - 0xdc], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfd8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004db876:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm cmp dword ptr [ebp - 0xe8], eax
  _asm jge L004db894
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov dword ptr [ebp - 0xe8], eax
L004db894:
  _asm jmp L004db667
L004db899:
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xe4], 0
  _asm je L004db8f8
  _asm add dword ptr [ebp - 0xdc], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2295
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004db8f8:
  _asm add dword ptr [ebp - 0xdc], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xfd9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm add eax, 0x20
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6b3d30]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x6b10e0
  _asm push eax
  _asm call FUN_00427c40
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm add eax, 0x32
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6b3d30]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x6b10e0
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004db9c3:
  ;
}
