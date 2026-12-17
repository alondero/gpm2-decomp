// MATCH: exact
// Oracle function at virtual address 0x0049fc90. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_0066dc37;
extern int DAT_0066e508;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00407d40();
int FUN_004087b0();
int FUN_00427b70();
int FUN_0049fa30();
int FUN_004f7540();
int FUN_00522490();
int FUN_005226a0();
int FUN_00522750();
int sprintf();
int strcpy();

int FUN_0049fc90()
{
  unsigned char local_pad[684];

  _asm lea eax, [ebp - 0x114]
  _asm mov dword ptr [ebp - 0x11c], eax
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm jne L0049fcc8
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L0049fcd7
L0049fcc8:
  _asm call FUN_004f7540
  _asm jmp L004a0922
  _asm jmp L0049fd07
L0049fcd7:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test ah, 2
  _asm jne L0049fcf8
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L0049fcfd
L0049fcf8:
  _asm jmp L0049fd07
L0049fcfd:
  _asm call FUN_0049fa30
  _asm jmp L004a0922
L0049fd07:
  _asm mov dword ptr [ebp - 0x130], 0x20
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm mov dword ptr [ebp - 0x274], 0
  _asm jmp L0049fd2d
L0049fd27:
  _asm inc dword ptr [ebp - 0x274]
L0049fd2d:
  _asm cmp dword ptr [ebp - 0x274], 0x27
  _asm jge L0049ff1f
  _asm mov dword ptr [ebp - 8], 0xffffffff
  _asm mov dword ptr [ebp - 0x288], 0
L0049fd4b:
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, dword ptr [ebp - 0x274]
  _asm jne L0049fe07
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L0049fdce
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L0049fddd
L0049fdce:
  _asm mov dword ptr [ebp - 0x28c], 1
  _asm jmp L0049fde7
L0049fddd:
  _asm mov dword ptr [ebp - 0x28c], 0
L0049fde7:
  _asm cmp dword ptr [ebp - 0x28c], 0
  _asm je L0049fe07
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm mov dword ptr [ebp - 8], eax
  _asm jmp L0049fe1a
  _asm jmp L0049fe0d
L0049fe07:
  _asm inc dword ptr [ebp - 0x288]
L0049fe0d:
  _asm cmp dword ptr [ebp - 0x288], 0x27
  _asm jl L0049fd4b
L0049fe1a:
  _asm cmp dword ptr [ebp - 8], -1
  _asm je L0049fee8
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, dword ptr [ebp - 0x274]
  _asm mov dword ptr [ebp + ecx*4 - 0x26c], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx ecx, word ptr [eax*2 + 0x651258]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x65125a]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x651256]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 6
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm mov ebx, 0x64
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x274]
  _asm mov dword ptr [ebp + eax*4 - 0x1cc], ecx
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651254]
  _asm mov ecx, dword ptr [ebp - 0x274]
  _asm mov dword ptr [ebp + ecx*4 - 0xa4], eax
  _asm jmp L0049ff1a
L0049fee8:
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, dword ptr [ebp - 0x274]
  _asm mov dword ptr [ebp + ecx*4 - 0x26c], eax
  _asm mov eax, dword ptr [ebp - 0x274]
  _asm mov dword ptr [ebp + eax*4 - 0x1cc], 0xfffffffd
  _asm mov eax, dword ptr [ebp - 0x274]
  _asm mov dword ptr [ebp + eax*4 - 0xa4], 0xfffffffd
L0049ff1a:
  _asm jmp L0049fd27
L0049ff1f:
  _asm mov dword ptr [ebp - 0x274], 0
  _asm jmp L0049ff34
L0049ff2e:
  _asm inc dword ptr [ebp - 0x274]
L0049ff34:
  _asm cmp dword ptr [ebp - 0x274], 0x26
  _asm jge L004a0157
  _asm mov dword ptr [ebp - 0x280], 0
  _asm jmp L0049ff56
L0049ff50:
  _asm inc dword ptr [ebp - 0x280]
L0049ff56:
  _asm cmp dword ptr [ebp - 0x280], 0x26
  _asm jge L004a0152
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0xa4]
  _asm cmp dword ptr [ebp + eax*4 - 0xa0], ecx
  _asm jle L004a0048
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1c8]
  _asm mov dword ptr [ebp - 0x278], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1cc]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x1c8], eax
  _asm mov eax, dword ptr [ebp - 0x278]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x1cc], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov dword ptr [ebp - 0x12c], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa4]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0x12c]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0xa4], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x268]
  _asm mov dword ptr [ebp - 0x12c], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x26c]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x268], eax
  _asm mov eax, dword ptr [ebp - 0x12c]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x26c], eax
  _asm jmp L0049ff50
L004a0048:
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0xa4]
  _asm cmp dword ptr [ebp + eax*4 - 0xa0], ecx
  _asm jne L004a014d
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x1cc]
  _asm cmp dword ptr [ebp + eax*4 - 0x1c8], ecx
  _asm jge L004a014d
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1c8]
  _asm mov dword ptr [ebp - 0x278], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1cc]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x1c8], eax
  _asm mov eax, dword ptr [ebp - 0x278]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x1cc], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov dword ptr [ebp - 0x12c], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa4]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0x12c]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0xa4], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x268]
  _asm mov dword ptr [ebp - 0x12c], eax
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x26c]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x268], eax
  _asm mov eax, dword ptr [ebp - 0x12c]
  _asm mov ecx, dword ptr [ebp - 0x280]
  _asm mov dword ptr [ebp + ecx*4 - 0x26c], eax
  _asm jmp L0049ff50
L004a014d:
  _asm jmp L0049ff50
L004a0152:
  _asm jmp L0049ff2e
L004a0157:
  _asm mov dword ptr [ebp - 0x27c], 0
  _asm jmp L004a016c
L004a0166:
  _asm inc dword ptr [ebp - 0x27c]
L004a016c:
  _asm cmp dword ptr [ebp - 0x27c], 6
  _asm jge L004a06f2
  _asm add dword ptr [ebp - 0x130], 0xf
  _asm mov eax, dword ptr [ebp - 0x27c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x26c]
  _asm mov dword ptr [ebp - 0x124], eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov dword ptr [ebp - 0x118], eax
  _asm cmp dword ptr [ebp - 0x27c], 0
  _asm jne L004a0200
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov dword ptr [ebp - 0x1d0], eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm push eax
  _asm call FUN_00522490
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x128], eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm push eax
  _asm call FUN_005226a0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x284], eax
L004a0200:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm push 0x2e
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x7189d4
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm mov ebx, 0x120
  _asm push 0
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm push 0x9f
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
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
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm jne L004a0393
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c00
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x290], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm push 0x21
  _asm mov eax, dword ptr [ebp - 0x290]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c01
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x294], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm push 0xd7
  _asm mov eax, dword ptr [ebp - 0x294]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004a06ed
L004a0393:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm push 0x21
  _asm mov eax, dword ptr [ebp - 0x27c]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, 1
  _asm jg L004a03fe
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jg L004a0426
L004a03fe:
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8d
  _asm jne L004a0466
L004a0426:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c01
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x298], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x298]
  _asm push eax
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004a06d0
L004a0466:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L004a049e
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L004a05c7
L004a049e:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L004a054b
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ee]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm push eax
  _asm push 0x7189d8
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm jmp L004a05c2
L004a054b:
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e4]
  _asm push eax
  _asm push 0x7189ec
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L004a05c2:
  _asm jmp L004a06d0
L004a05c7:
  _asm cmp dword ptr [ebp - 0x27c], 0
  _asm jne L004a05e0
  _asm mov byte ptr [ebp - 0x108], 0
  _asm jmp L004a06d0
L004a05e0:
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm push eax
  _asm lea eax, [ebp - 0x2a4]
  _asm push eax
  _asm call FUN_00522750
  _asm add esp, 0xc
  _asm lea ecx, [ebp - 0x114]
  _asm mov edx, dword ptr [eax]
  _asm mov dword ptr [ecx], edx
  _asm mov edx, dword ptr [eax + 4]
  _asm mov dword ptr [ecx + 4], edx
  _asm mov eax, dword ptr [eax + 8]
  _asm mov dword ptr [ecx + 8], eax
  _asm movsx eax, word ptr [ebp - 0x114]
  _asm test eax, eax
  _asm je L004a0662
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2672
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2a8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x2a8]
  _asm push eax
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004a06d0
L004a0662:
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm movsx eax, word ptr [eax + 4]
  _asm mov dword ptr [ebp - 0x270], eax
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm movsx eax, word ptr [eax + 6]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm movsx eax, word ptr [eax + 8]
  _asm mov dword ptr [ebp - 0x120], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm push 0xd2
  _asm push 0x7189fc
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x120]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x270]
  _asm push eax
  _asm push 0x718a00
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L004a06d0:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm push 0xd8
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004a06ed:
  _asm jmp L004a0166
L004a06f2:
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, 1
  _asm jg L004a0742
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jg L004a076a
L004a0742:
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8d
  _asm jne L004a07aa
L004a076a:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c01
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2ac], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x2ac]
  _asm push eax
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004a08e1
L004a07aa:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L004a0857
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e2]
  _asm push eax
  _asm push 0x718a10
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm jmp L004a08e1
L004a0857:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L004a08ac
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm movsx eax, word ptr [eax + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm movsx eax, word ptr [eax + 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm movsx eax, word ptr [eax + 2]
  _asm push eax
  _asm push 0x718a24
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm jmp L004a08e1
L004a08ac:
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm movsx eax, word ptr [eax + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm movsx eax, word ptr [eax + 4]
  _asm push eax
  _asm push 0x718a38
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L004a08e1:
  _asm push 0xb
  _asm push 0xf
  _asm push 0x3c
  _asm push 0x2f
  _asm push 0xd5
  _asm call FUN_00427b70
  _asm add esp, 0x14
  _asm push 0
  _asm push 0x2f
  _asm mov ebx, 0x107
  _asm push 0
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004a0922:
  ;
}
