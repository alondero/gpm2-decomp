// MATCH: exact
// Oracle function at virtual address 0x0047bbc0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069cf0c;
extern int DAT_0069eb24;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00716250;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_00403830();
int FUN_004039a0();
int FUN_00405530();
int FUN_00427b70();
int FUN_0043d6a0();
int FUN_0047c3e0();
int sprintf();

int FUN_0047bbc0()
{
  unsigned char local_pad[96];

  _asm mov dword ptr [ebp - 0x50], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm mov dword ptr [ebp - 0x34], 0xaa
  _asm mov dword ptr [ebp - 0x20], 0x10e
  _asm mov dword ptr [ebp - 0x3c], 0
  _asm mov dword ptr [ebp - 0x30], 0
  _asm mov dword ptr [ebp - 0x50], 0
  _asm jmp L0047bc02
L0047bbff:
  _asm inc dword ptr [ebp - 0x50]
L0047bc02:
  _asm cmp dword ptr [ebp - 0x50], 0x10
  _asm jge L0047bdcb
  _asm mov dword ptr [ebp - 0x3c], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L0047bc22
L0047bc1f:
  _asm inc dword ptr [ebp - 4]
L0047bc22:
  _asm cmp dword ptr [ebp - 4], 0x16
  _asm jae L0047bce5
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ed20]
  _asm and eax, 0xff
  _asm cmp eax, 0xff
  _asm je L0047bce0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69edb6]
  _asm and eax, 0xff
  _asm sub eax, dword ptr [ebp - 0x50]
  _asm test eax, eax
  _asm jle L0047bce0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 4]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69edd4]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ed3e]
  _asm sub edx, edx
  _asm div ebx
  _asm add dword ptr [ebp - 0x3c], eax
L0047bce0:
  _asm jmp L0047bc1f
L0047bce5:
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L0047bcf4
L0047bcf1:
  _asm inc dword ptr [ebp - 4]
L0047bcf4:
  _asm cmp dword ptr [ebp - 4], 0x14
  _asm jge L0047bdb4
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee10]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0047bdaf
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee74]
  _asm and eax, 0xff
  _asm sub eax, dword ptr [ebp - 0x50]
  _asm test eax, eax
  _asm jle L0047bdaf
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 4]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69ee88]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ee24]
  _asm sub edx, edx
  _asm div ebx
  _asm add dword ptr [ebp - 0x3c], eax
L0047bdaf:
  _asm jmp L0047bcf1
L0047bdb4:
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm cmp dword ptr [ebp - 0x30], eax
  _asm jae L0047bdc6
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm mov dword ptr [ebp - 0x30], eax
L0047bdc6:
  _asm jmp L0047bbff
L0047bdcb:
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm mov dword ptr [ebp - 0x4c], 0x64
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x4c]
  _asm imul eax, dword ptr [ebp - 0x4c]
  _asm cmp eax, dword ptr [ebp - 0x30]
  _asm je L0047bdfd
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x4c]
  _asm inc eax
  _asm imul eax, dword ptr [ebp - 0x4c]
  _asm mov dword ptr [ebp - 0x30], eax
L0047bdfd:
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x30], eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x4c]
  _asm imul eax, dword ptr [ebp - 0x4c]
  _asm cmp eax, dword ptr [ebp - 0x30]
  _asm je L0047be31
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x4c]
  _asm inc eax
  _asm imul eax, dword ptr [ebp - 0x4c]
  _asm mov dword ptr [ebp - 0x30], eax
L0047be31:
  _asm cmp dword ptr [ebp - 0x30], 0x2710
  _asm jae L0047be51
  _asm mov dword ptr [ebp - 0x4c], 0xa
  _asm mov dword ptr [ebp - 0x38], 1
  _asm jmp L0047be7f
L0047be51:
  _asm cmp dword ptr [ebp - 0x30], 0x186a0
  _asm jae L0047be71
  _asm mov dword ptr [ebp - 0x4c], 0x64
  _asm mov dword ptr [ebp - 0x38], 0xa
  _asm jmp L0047be7f
L0047be71:
  _asm mov dword ptr [ebp - 0x4c], 0x3e8
  _asm mov dword ptr [ebp - 0x38], 0x64
L0047be7f:
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm sub edx, edx
  _asm div ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm mov dword ptr [ebp - 0x28], eax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x38]
  _asm mov dword ptr [ebp - 0x4c], eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 0x30], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x50], 0
  _asm jmp L0047bec6
L0047bec3:
  _asm inc dword ptr [ebp - 0x50]
L0047bec6:
  _asm cmp dword ptr [ebp - 0x50], 0xb
  _asm jge L0047bf3a
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x50]
  _asm mov edx, ecx
  _asm shl ecx, 4
  _asm add ecx, edx
  _asm sub eax, ecx
  _asm push eax
  _asm push 0x9f
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x50]
  _asm mov edx, ecx
  _asm shl ecx, 4
  _asm add ecx, edx
  _asm sub eax, ecx
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm mov ecx, dword ptr [ebp - 0x50]
  _asm mov edx, ecx
  _asm shl ecx, 4
  _asm add ecx, edx
  _asm add ecx, 7
  _asm sub eax, ecx
  _asm push eax
  _asm push 0x6e
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm sub edx, edx
  _asm div ecx
  _asm imul eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm call FUN_00403830
  _asm add esp, 0x10
  _asm add eax, 2
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm jmp L0047bec3
L0047bf3a:
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm inc eax
  _asm push eax
  _asm push 0x212
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm inc eax
  _asm push eax
  _asm push 0x9f
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm inc eax
  _asm push eax
  _asm push 0x9f
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm sub eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm push 0x9f
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x50], 0
  _asm jmp L0047bf87
L0047bf84:
  _asm inc dword ptr [ebp - 0x50]
L0047bf87:
  _asm cmp dword ptr [ebp - 0x50], 0x10
  _asm jge L0047c24e
  _asm mov dword ptr [ebp - 0x3c], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L0047bfa7
L0047bfa4:
  _asm inc dword ptr [ebp - 4]
L0047bfa7:
  _asm cmp dword ptr [ebp - 4], 0x16
  _asm jae L0047c06a
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ed20]
  _asm and eax, 0xff
  _asm cmp eax, 0xff
  _asm je L0047c065
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69edb6]
  _asm and eax, 0xff
  _asm sub eax, dword ptr [ebp - 0x50]
  _asm test eax, eax
  _asm jle L0047c065
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 4]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69edd4]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ed3e]
  _asm sub edx, edx
  _asm div ebx
  _asm add dword ptr [ebp - 0x3c], eax
L0047c065:
  _asm jmp L0047bfa4
L0047c06a:
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm imul eax, dword ptr [ebp - 0x34]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x24], eax
  _asm push 0xbc
  _asm push 0xca
  _asm push 0xdc
  _asm push 0xa
  _asm push 8
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm neg eax
  _asm push eax
  _asm push 0x12
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*2]
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add eax, 0xa0
  _asm push eax
  _asm call FUN_0047c3e0
  _asm add esp, 0x24
  _asm mov dword ptr [ebp - 0x1c], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L0047c0c9
L0047c0c6:
  _asm inc dword ptr [ebp - 4]
L0047c0c9:
  _asm cmp dword ptr [ebp - 4], 0x14
  _asm jge L0047c189
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee10]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0047c184
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ee74]
  _asm and eax, 0xff
  _asm sub eax, dword ptr [ebp - 0x50]
  _asm test eax, eax
  _asm jle L0047c184
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm shl ecx, 2
  _asm movsx edx, word ptr DAT_006dc7e0
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov ebx, dword ptr [ebp - 4]
  _asm mov bl, byte ptr [ebx + edx*4 + 0x69ee88]
  _asm and ebx, 0xff
  _asm mov eax, dword ptr [ecx + eax*4 + 0x69ee24]
  _asm sub edx, edx
  _asm div ebx
  _asm add dword ptr [ebp - 0x1c], eax
L0047c184:
  _asm jmp L0047c0c6
L0047c189:
  _asm push 0x19
  _asm push 0xe0
  _asm push 0x64
  _asm push 0xa
  _asm push 8
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm imul eax, dword ptr [ebp - 0x34]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x30]
  _asm neg eax
  _asm push eax
  _asm push 0x12
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm sub eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*2]
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add eax, 0xa0
  _asm push eax
  _asm call FUN_0047c3e0
  _asm add esp, 0x24
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm add ecx, dword ptr [ebp - 0x50]
  _asm cmp eax, ecx
  _asm jg L0047c219
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*2]
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add eax, 0xaa
  _asm push eax
  _asm movsx eax, word ptr DAT_0069eb24
  _asm add eax, dword ptr [ebp - 0x50]
  _asm sub eax, 0xf
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm jmp L0047c249
L0047c219:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*2]
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add eax, 0xaa
  _asm push eax
  _asm movsx eax, word ptr DAT_0069eb24
  _asm add eax, dword ptr [ebp - 0x50]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
L0047c249:
  _asm jmp L0047bf84
L0047c24e:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18ba
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x54], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 0x11
  _asm push eax
  _asm push 0x145
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18bb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x58], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 0x13
  _asm push eax
  _asm push 0xd2
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18bc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x5c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 0x28
  _asm push eax
  _asm push 0xd2
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xca
  _asm push 0xf
  _asm push 0x5a
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 0x13
  _asm push eax
  _asm push 0x6e
  _asm call FUN_00427b70
  _asm add esp, 0x14
  _asm push 0xe0
  _asm push 0xf
  _asm push 0x5a
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 0x28
  _asm push eax
  _asm push 0x6e
  _asm call FUN_00427b70
  _asm add esp, 0x14
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm movsx eax, word ptr DAT_00716250
  _asm push eax
  _asm call FUN_0043d6a0
  _asm add esp, 8
  _asm cmp dword ptr [ebp - 0x4c], 1
  _asm jne L0047c383
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm push 0x718688
  _asm lea eax, [ebp - 0x18]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L0047c3bd
L0047c383:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18bd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x60], 0x6dace0
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm lea eax, [ebp - 0x18]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
L0047c3bd:
  _asm push 0
  _asm push 0x4e
  _asm push 0x6e
  _asm lea eax, [ebp - 0x18]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0047c3cf:
  ;
}
