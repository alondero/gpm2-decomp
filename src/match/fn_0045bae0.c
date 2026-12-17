// MATCH: exact
// Oracle function at virtual address 0x0045bae0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006dc704;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_00403460();
int FUN_0044d760();
int FUN_0044d8a0();
int FUN_00456dc0();
int FUN_00459eb0();
int FUN_0045c000();
int FUN_00475390();
int FUN_004c17b0();
int FUN_004c9950();
int FUN_004ce4c0();
int sprintf();

int FUN_0045bae0()
{
  unsigned char local_pad[272];

  _asm mov dword ptr [ebp - 0xec], 0
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm call FUN_004ce4c0
  _asm add esp, 4
  _asm test eax, eax
  _asm jne L0045bb11
  _asm xor eax, eax
  _asm jmp L0045bfed
L0045bb11:
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm dec eax
  _asm cmp eax, dword ptr [ebp + 0x14]
  _asm jne L0045bb44
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xf8], eax
  _asm jmp L0045bb4d
L0045bb44:
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm mov dword ptr [ebp - 0xf8], eax
L0045bb4d:
  _asm cmp dword ptr [ebp - 0xf8], 0x10
  _asm jl L0045bb61
  _asm xor eax, eax
  _asm jmp L0045bfed
L0045bb61:
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm movsx eax, byte ptr [eax + 0x69ced4]
  _asm cmp eax, dword ptr [ebp - 0xf8]
  _asm jge L0045bc3b
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045bc3b
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a50
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm lea eax, [ebp - 0xe8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1a51
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6e8a00
  _asm push 0x104
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm lea eax, [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 7
  _asm jne L0045bc3b
  _asm xor eax, eax
  _asm jmp L0045bfed
L0045bc3b:
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0045c000
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L0045bce3
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3bb1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm lea eax, [ebp - 0xe8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1a51
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6e8a00
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm lea eax, [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d8a0
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm jmp L0045bfed
L0045bce3:
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp + 0x14]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [eax*2 + 0x6b2250]
  _asm mov dword ptr [ebp - 0xf4], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xf4]
  _asm cmp dword ptr [eax*4 + 0x69f4ec], ecx
  _asm jb L0045bf13
  _asm push 0xa
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004c17b0
  _asm add esp, 8
  _asm cmp eax, 1
  _asm jne L0045bf13
  _asm mov dword ptr [ebp - 0xec], 1
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm push 0xf
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*2]
  _asm mov ecx, dword ptr [ebp + 0xc]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov word ptr [eax + ecx + 0x6b47ae], 0x64
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f159]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0xf8]
  _asm jge L0045bdd7
  _asm cmp dword ptr [ebp + 0x10], 0xa
  _asm je L0045bdd7
  _asm mov eax, dword ptr [ebp + 8]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp + 0xc]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm mov byte ptr [eax + ecx + 0x6b47d6], 0
L0045bdd7:
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00459eb0
  _asm add esp, 8
  _asm mov ecx, dword ptr [ebp + 8]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov edx, dword ptr [ebp + 0xc]
  _asm lea edx, [edx + edx*8]
  _asm shl edx, 4
  _asm mov word ptr [ecx + edx + 0x6b47f4], ax
  _asm push 1
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f159]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xf8]
  _asm cmp eax, ecx
  _asm jg L0045be50
  _asm mov eax, ecx
L0045be50:
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp + 0x10]
  _asm mov byte ptr [edx + ecx*4 + 0x69f159], al
  _asm cmp dword ptr [ebp + 0x18], 1
  _asm jne L0045bf0e
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045bf0e
  _asm cmp dword ptr [ebp + 0x10], 0xb
  _asm jl L0045beba
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm sub eax, 0xb
  _asm mov dword ptr [ebp - 0xf0], eax
  _asm jmp L0045bec3
L0045beba:
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov dword ptr [ebp - 0xf0], eax
L0045bec3:
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm push 0x7179a0
  _asm lea eax, [ebp - 0xe8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm push eax
  _asm push 0x14a0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm shl eax, 5
  _asm add eax, dword ptr DAT_006dc704
  _asm push eax
  _asm lea eax, [ebp - 0xe8]
  _asm push eax
  _asm call FUN_00403460
  _asm add esp, 0x10
L0045bf0e:
  _asm jmp L0045bfe2
L0045bf13:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045bfe2
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp + 0x14]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [eax*2 + 0x6b2250]
  _asm mov dword ptr [ebp - 0xf4], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xf4]
  _asm cmp dword ptr [eax*4 + 0x69f4ec], ecx
  _asm jae L0045bfe2
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1a53
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a52
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x110], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x110]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L0045bfe2:
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm jmp L0045bfed
L0045bfed:
  ;
}
