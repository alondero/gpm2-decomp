// MATCH: exact
// Oracle function at virtual address 0x0047d490. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c99c;
extern int DAT_0069cf0c;
extern int DAT_0069eb24;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_0044d6a0();
int FUN_004a61e0();
int FUN_004a63f0();
int sprintf();

int FUN_0047d490()
{
  unsigned char local_pad[152];

  _asm mov dword ptr [ebp - 8], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm mov dword ptr [ebp - 0x74], 0x11c
  _asm jmp L0047da30
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee10]
  _asm and eax, 0xff
  _asm cmp eax, 0x1a
  _asm jne L0047d618
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fa8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x78], 0x6dace0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 2
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ee24]
  _asm push eax
  _asm push 0x7186a0
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0x74], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1faf
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x7c], 0x6dace0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee74]
  _asm and eax, 0xff
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee88]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x74], 0x1e
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0047d809
L0047d618:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x74], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18cb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x80], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm add dword ptr [ebp - 0x74], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 2
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ee24]
  _asm push eax
  _asm push 0x7186a4
  _asm call FUN_004a61e0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x70], eax
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee88]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0047d726
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18cc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x84], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0047d809
L0047d726:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18cd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x88], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee88]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x7186a8
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0x74], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x70], eax
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18ce
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x8c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x8c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0047d809:
  _asm mov dword ptr [ebp - 0x74], 0x14c
  _asm jmp L0047d818
L0047d815:
  _asm inc dword ptr [ebp - 8]
L0047d818:
  _asm cmp dword ptr [ebp - 8], 0x14
  _asm jge L0047d911
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 8]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee10]
  _asm and eax, 0xff
  _asm cmp eax, 0x1a
  _asm jge L0047d90c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 8]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee74]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm add eax, ecx
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm cmp eax, ecx
  _asm jge L0047d90c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 8]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 8]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69ee88]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ee24]
  _asm sub edx, edx
  _asm div ebx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 8]
  _asm mov cl, byte ptr [edx + ecx*4 + 0x69ee74]
  _asm and ecx, 0xff
  _asm imul eax, ecx
  _asm add dword ptr [ebp - 4], eax
L0047d90c:
  _asm jmp L0047d815
L0047d911:
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x74], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18cf
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x90], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm add dword ptr [ebp - 0x74], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 0x7186ac
  _asm call FUN_004a61e0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x70], eax
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18d0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x94], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x74], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18d1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x98], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm push 0x137
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp + 8], 0
  _asm je L0047da30
  _asm push 0x5c
  _asm push 0xaa
  _asm push 0x12c
  _asm push 0x137
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0047da30:
  ;
}
