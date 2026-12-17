// MATCH: exact
// Oracle function at virtual address 0x0047ec10. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_006dc704;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_0047e350();
int FUN_0047f0a0();
int FUN_0047f1a0();
int FUN_0047f320();
int FUN_004e4810();

int FUN_0047ec10()
{
  unsigned char local_pad[68];

  _asm mov dword ptr [ebp - 0x1c], 0
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov dword ptr [ebp - 0x18], eax
  _asm push 0xd
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm push 0
  _asm call FUN_0047f0a0
  _asm add esp, 4
  _asm push 0
  _asm call FUN_0047f1a0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x14], 0x87
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f41
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x20], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f42
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x24], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0x8c
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f43
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x28], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0xdc
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f44
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0x13a
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f45
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x30], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0047ed79
L0047ed73:
  _asm inc dword ptr [ebp - 0x1c]
  _asm inc dword ptr [ebp - 0x18]
L0047ed79:
  _asm cmp dword ptr [ebp - 0x1c], 0xa
  _asm jge L0047ef91
  _asm cmp dword ptr [ebp - 0x18], 0x1a
  _asm jge L0047ef91
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm call FUN_0047f320
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x9b
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax*4 + 0x6b7430]
  _asm mov eax, dword ptr [eax*4 + 0x71e380]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 8], 0x89
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x9c
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L0047edfc
L0047edf9:
  _asm inc dword ptr [ebp - 4]
L0047edfc:
  _asm mov eax, 5
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov ecx, dword ptr [ecx*4 + 0x6b7430]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm movsx ecx, word ptr [ecx + edx + 0x6b2e40]
  _asm sub eax, ecx
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jle L0047ee50
  _asm mov eax, dword ptr DAT_006dc704
  _asm add eax, 0xa500
  _asm push eax
  _asm push 0x10
  _asm push 0x10
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm add dword ptr [ebp - 8], 0xe
  _asm jmp L0047edf9
L0047ee50:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0xdc
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax*4 + 0x6b7430]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b2e32]
  _asm mov eax, dword ptr [eax*4 + 0x71e800]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0x10
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax*4 + 0x6b7430]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0047e350
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0047ef5c
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax*4 + 0x6b7430]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b2e40]
  _asm cmp dword ptr [eax*4 + 0x717ec8], 0
  _asm je L0047ef50
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax*4 + 0x6b7430]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm shl ecx, 2
  _asm mov ax, word ptr [ecx + eax*2 + 0x69eccc]
  _asm and eax, 0xffff
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov ecx, dword ptr [ecx*4 + 0x6b7430]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm movsx ecx, word ptr [ecx + edx + 0x6b2e40]
  _asm cdq
  _asm idiv dword ptr [ecx*4 + 0x717ec8]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm cmp eax, 9
  _asm jl L0047ef3e
  _asm mov eax, 9
L0047ef3e:
  _asm test eax, eax
  _asm jg L0047ef48
  _asm xor eax, eax
L0047ef48:
  _asm mov dword ptr [ebp - 0x10], eax
  _asm jmp L0047ef57
L0047ef50:
  _asm mov dword ptr [ebp - 0x10], 9
L0047ef57:
  _asm jmp L0047ef63
L0047ef5c:
  _asm mov dword ptr [ebp - 0x10], 0
L0047ef63:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x9d
  _asm push eax
  _asm push 0x1eb
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov eax, dword ptr [eax*4 + 0x716050]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0047ed73
L0047ef91:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26a2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x34], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b3c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x38], 0x6dace0
  _asm push 0x40
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004e4810
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f46
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x3c], 0x6dace0
  _asm push 0
  _asm push 0x50
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f47
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x40], 0x6dace0
  _asm push 0
  _asm push 0x60
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f48
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x44], 0x6dace0
  _asm push 0
  _asm push 0x70
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0047f093:
  ;
}
