// MATCH: exact
// Oracle function at virtual address 0x004a5ce0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004433b0();
int FUN_0044d6a0();
int FUN_00476150();
int FUN_0049d850();
int FUN_004a6300();
int FUN_004a7600();
int FUN_004a76f0();
int sprintf();
int strcpy();

int FUN_004a5ce0()
{
  unsigned char local_pad[64];

  _asm mov dword ptr [ebp - 0x30], 0x78
  _asm cmp dword ptr [ebp + 8], 4
  _asm jl L004a5d30
  _asm cmp dword ptr [ebp + 8], 6
  _asm jl L004a5d1a
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0xa0
  _asm mov dword ptr [ebp - 0x34], eax
  _asm jmp L004a5d2b
L004a5d1a:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x82
  _asm mov dword ptr [ebp - 0x34], eax
L004a5d2b:
  _asm jmp L004a5d3f
L004a5d30:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x64
  _asm mov dword ptr [ebp - 0x34], eax
L004a5d3f:
  _asm push 0x10
  _asm push 0x36
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0xa0
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp + 8], 6
  _asm jne L004a5d8e
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x651610]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x28], eax
  _asm mov dword ptr [ebp - 4], 4
  _asm jmp L004a5dd0
L004a5d8e:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515b0]
  _asm mov dword ptr [ebp - 0x28], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515bc]
  _asm mov dword ptr [ebp - 4], eax
L004a5dd0:
  _asm push 4
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm push 0x10
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm cmp dword ptr [ebp + 8], 6
  _asm jne L004a5e57
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm add eax, 0x258
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x38], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0x9b
  _asm push eax
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call FUN_004433b0
  _asm add esp, 0x14
  _asm jmp L004a5fa0
L004a5e57:
  _asm cmp dword ptr [ebp + 8], 5
  _asm jge L004a5f49
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515b0]
  _asm push eax
  _asm push 0x718b38
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0x9b
  _asm push eax
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call FUN_004433b0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c1b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x3c], 0x6dace0
  _asm push 0
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm call FUN_004433b0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515bc]
  _asm push eax
  _asm push 0x718b3c
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call FUN_004433b0
  _asm add esp, 0x14
  _asm jmp L004a5fa0
L004a5f49:
  _asm cmp dword ptr [ebp + 8], 5
  _asm jne L004a5fa0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515b0]
  _asm push eax
  _asm push 0x718b40
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0x9b
  _asm push eax
  _asm lea eax, [ebp - 0x24]
  _asm push eax
  _asm call FUN_004433b0
  _asm add esp, 0x14
L004a5fa0:
  _asm cmp dword ptr [ebp + 8], 4
  _asm jge L004a6006
  _asm push 0
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0xd7
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515b0]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm imul eax, dword ptr [ecx + 0x6515c8]
  _asm push eax
  _asm push 0x718b48
  _asm call FUN_004a6300
  _asm add esp, 0x18
  _asm jmp L004a6109
L004a6006:
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L004a606c
  _asm push 0
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0xd7
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515b0]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm imul eax, dword ptr [ecx + 0x6515cc]
  _asm push eax
  _asm push 0x718b4c
  _asm call FUN_004a6300
  _asm add esp, 0x18
  _asm jmp L004a6109
L004a606c:
  _asm cmp dword ptr [ebp + 8], 5
  _asm jne L004a60d2
  _asm push 0
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0xd7
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm movsx eax, word ptr [ecx + eax*2 + 0x6515b0]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm imul eax, dword ptr [ecx + 0x6515d0]
  _asm push eax
  _asm push 0x718b50
  _asm call FUN_004a6300
  _asm add esp, 0x18
  _asm jmp L004a6109
L004a60d2:
  _asm cmp dword ptr [ebp + 8], 6
  _asm jne L004a6109
  _asm push 0
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0xd7
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004a76f0
  _asm add esp, 4
  _asm push eax
  _asm push 0x718b54
  _asm call FUN_004a6300
  _asm add esp, 0x18
L004a6109:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c1c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x40], 0x6dace0
  _asm push 0
  _asm push 0x82
  _asm push 0x133
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm call FUN_004433b0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm push 0x3c
  _asm push 0x133
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004a7600
  _asm add esp, 4
  _asm push eax
  _asm push 0x718b58
  _asm call FUN_004a6300
  _asm add esp, 0x18
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L004a61cd
  _asm push 0x11
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm push 0x28
  _asm push 0xdc
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm add eax, 0x64
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm push 0x11
  _asm push 0x6e
  _asm push 0x136
  _asm push 0x1e
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L004a61cd:
  ;
}
