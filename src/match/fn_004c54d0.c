// MATCH: exact
// Oracle function at virtual address 0x004c54d0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_005ca094;
extern int DAT_00645d02;
extern int DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern int DAT_007208a0;
int FUN_0040b0a0();
int FUN_0044d760();
int FUN_00475390();
int FUN_004a6370();
int FUN_004c3df0();
int FUN_004c59e0();
int FUN_004e59b0();
int rand();
int sprintf();

int FUN_004c54d0()
{
  unsigned char local_pad[372];

  _asm xor eax, eax
  _asm mov al, byte ptr DAT_005ca094
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x5ca190]
  _asm mov dword ptr [ebp - 8], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_005ca094
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x5ca194]
  _asm mov dword ptr [ebp - 4], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_005ca094
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x5ca198]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, dword ptr DAT_00717610
  _asm mov dword ptr [ebp - 0x170], eax
  _asm jmp L004c59a5
  _asm jmp L004c59d1
L004c553f:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_005ca094
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm cmp dword ptr [eax + 0x5ca184], 2
  _asm je L004c5581
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm jne L004c5577
  _asm call FUN_004c3df0
  _asm jmp L004c557c
L004c5577:
  _asm call FUN_0040b0a0
L004c557c:
  _asm jmp L004c59d1
L004c5581:
  _asm cmp dword ptr DAT_00717610, 2
  _asm jne L004c5898
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2199
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x148], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2198
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x14c], 0x6dace0
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x148]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 6
  _asm jne L004c5898
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x144], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_005ca094
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x5ca18c]
  _asm mov dword ptr [ebp - 0x140], eax
  _asm mov eax, dword ptr [ebp - 0x144]
  _asm mov dword ptr [ebp - 0x174], eax
  _asm jmp L004c586c
L004c5645:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2199
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x150], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x219a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x154], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x150]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x154]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xc], 0
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov dword ptr [ebp - 4], eax
  _asm jmp L004c5898
L004c56c5:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2199
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x158], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x219b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x15c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x158]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x15c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L004c5898
L004c5732:
  _asm cmp dword ptr [ebp - 8], 0
  _asm jne L004c57d3
  _asm mov dword ptr [ebp - 8], 0xc350
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x219c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x160], 0x6dace0
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x160]
  _asm push eax
  _asm lea eax, [ebp - 0x13c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2199
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x164], 0x6e8a00
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x164]
  _asm push eax
  _asm lea eax, [ebp - 0x13c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L004c5862
L004c57d3:
  _asm shl dword ptr [ebp - 8], 1
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x219d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x168], 0x6dace0
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x168]
  _asm push eax
  _asm lea eax, [ebp - 0x13c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2199
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x16c], 0x6e8a00
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x16c]
  _asm push eax
  _asm lea eax, [ebp - 0x13c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004c5862:
  _asm jmp L004c5898
  _asm jmp L004c5898
L004c586c:
  _asm cmp dword ptr [ebp - 0x174], 0
  _asm je L004c5645
  _asm cmp dword ptr [ebp - 0x174], 1
  _asm jl L004c5732
  _asm cmp dword ptr [ebp - 0x174], 2
  _asm jle L004c56c5
  _asm jmp L004c5732
L004c5898:
  _asm cmp dword ptr [ebp - 8], 0
  _asm je L004c58b8
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 0x18
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
L004c58b8:
  _asm cmp dword ptr [ebp - 4], 0
  _asm je L004c58e3
  _asm mov al, byte ptr [ebp - 4]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a1], al
L004c58e3:
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004c58fd
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c59e0
  _asm add esp, 4
L004c58fd:
  _asm mov dword ptr [ebp - 0x10], 0xffffffff
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004c5925
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c59e0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x10], 1
L004c5925:
  _asm cmp dword ptr [ebp - 8], 0
  _asm je L004c5936
  _asm mov dword ptr [ebp - 0x10], 0
L004c5936:
  _asm cmp dword ptr [ebp - 4], 0
  _asm je L004c5947
  _asm mov dword ptr [ebp - 0x10], 2
L004c5947:
  _asm cmp dword ptr [ebp - 0x10], -1
  _asm je L004c597c
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm shl eax, 2
  _asm or eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm push 0x10
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004c597c:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm jne L004c5996
  _asm call FUN_004c3df0
  _asm jmp L004c599b
L004c5996:
  _asm call FUN_0040b0a0
L004c599b:
  _asm jmp L004c59d1
  _asm jmp L004c59d1
L004c59a5:
  _asm cmp dword ptr [ebp - 0x170], 0
  _asm je L004c59d1
  _asm cmp dword ptr [ebp - 0x170], 1
  _asm je L004c553f
  _asm cmp dword ptr [ebp - 0x170], 2
  _asm je L004c5581
  _asm jmp L004c59d1
L004c59d1:
  ;
}
