// MATCH: exact
// Oracle function at virtual address 0x0050f5f0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_0066d26a;
extern int DAT_0067dbd0;
extern int DAT_006811a0;
extern int DAT_006ac4cc;
extern int DAT_006ac4cd;
extern int DAT_006ac4ce;
int FUN_00522c70();
int FUN_00522ca0();
int rand();

int FUN_0050f5f0()
{
  unsigned char local_pad[520];

  _asm mov dword ptr [ebp - 0x14c], 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm sar eax, 1
  _asm movsx ecx, word ptr DAT_006811a0
  _asm cmp eax, ecx
  _asm jg L0050f663
  _asm movsx eax, word ptr DAT_006811a0
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 4]
  _asm sar ecx, 1
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x200], eax
  _asm jmp L0050f66d
L0050f663:
  _asm mov dword ptr [ebp - 0x200], 1
L0050f66d:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1e]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x21]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0xac], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006ac4cc
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_006ac4cd
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm xor ecx, ecx
  _asm mov cx, word ptr DAT_006ac4ce
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0xa4], eax
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm imul eax, dword ptr DAT_0067dbd0
  _asm mov dword ptr [ebp - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm imul eax, dword ptr [ebp - 0xa4]
  _asm add dword ptr [ebp - 0xa0], eax
  _asm mov dword ptr [ebp - 0x1f8], 0
  _asm jmp L0050f71e
L0050f718:
  _asm inc dword ptr [ebp - 0x1f8]
L0050f71e:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x1f8]
  _asm jle L0050faf0
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L0050fa6b
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651256]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm movsx ecx, word ptr [ecx*2 + 0x651258]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm movsx ecx, word ptr [ecx*2 + 0x65125a]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm movsx ecx, word ptr [ecx*2 + 0x65125c]
  _asm lea eax, [ecx + eax*8]
  _asm mov dword ptr [ebp - 0x1fc], eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e4]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4e6]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4e8]
  _asm lea eax, [ecx + eax*8]
  _asm add dword ptr [ebp - 0x1fc], eax
  _asm movsx eax, word ptr DAT_006811a0
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 4]
  _asm sar ecx, 1
  _asm sub eax, ecx
  _asm imul eax, dword ptr DAT_0067dbd0
  _asm add dword ptr [ebp - 0x1fc], eax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm imul eax, dword ptr [ebp - 0xa4]
  _asm add dword ptr [ebp - 0x1fc], eax
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0x1fc], eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm add eax, dword ptr [ebp - 0xac]
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x21], al
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L0050f98f
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 8]
  _asm cmp eax, 0x86
  _asm je L0050f973
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 8]
  _asm cmp eax, 0x85
  _asm jne L0050f98f
L0050f973:
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x21]
L0050f98f:
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0x1fc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f0], dx
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 0x1fc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ee], dx
  _asm mov ecx, 0xea60
  _asm mov eax, dword ptr [ebp - 0x1fc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ec], dx
  _asm mov ecx, 0x36ee80
  _asm mov eax, dword ptr [ebp - 0x1fc]
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x3c
  _asm sub edx, edx
  _asm div ecx
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4ea], dx
  _asm jmp L0050faeb
L0050fa6b:
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L0050fac5
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L0050fad4
L0050fac5:
  _asm mov dword ptr [ebp - 0x204], 1
  _asm jmp L0050fade
L0050fad4:
  _asm mov dword ptr [ebp - 0x204], 0
L0050fade:
  _asm cmp dword ptr [ebp - 0x204], 0
  _asm je L0050faeb
L0050faeb:
  _asm jmp L0050f718
L0050faf0:
  _asm mov dword ptr [ebp - 0x1f0], 0
  _asm jmp L0050fb05
L0050faff:
  _asm inc dword ptr [ebp - 0x1f0]
L0050fb05:
  _asm cmp dword ptr [ebp - 0x1f0], 0x27
  _asm jge L0050fc95
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov dword ptr [ebp + ecx*4 - 0x1e8], eax
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L0050fb7f
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L0050fb8e
L0050fb7f:
  _asm mov dword ptr [ebp - 0x208], 1
  _asm jmp L0050fb98
L0050fb8e:
  _asm mov dword ptr [ebp - 0x208], 0
L0050fb98:
  _asm cmp dword ptr [ebp - 0x208], 0
  _asm jne L0050fbcc
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov dword ptr [ebp + eax*4 - 0x148], 0xfffffffd
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov dword ptr [ebp + eax*4 - 0x9c], 0xfffffffd
  _asm jmp L0050fc90
L0050fbcc:
  _asm inc dword ptr [ebp - 0x14c]
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx ecx, word ptr [eax*2 + 0x65125a]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ebp - 0x1f0]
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
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm mov ebx, 0x64
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x651258]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov dword ptr [ebp + eax*4 - 0x148], ecx
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651254]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov dword ptr [ebp + ecx*4 - 0x9c], eax
L0050fc90:
  _asm jmp L0050faff
L0050fc95:
  _asm mov dword ptr [ebp - 0x1f0], 0
  _asm jmp L0050fcaa
L0050fca4:
  _asm inc dword ptr [ebp - 0x1f0]
L0050fcaa:
  _asm cmp dword ptr [ebp - 0x1f0], 0x26
  _asm jge L0050fecd
  _asm mov dword ptr [ebp - 0x1f4], 0
  _asm jmp L0050fccc
L0050fcc6:
  _asm inc dword ptr [ebp - 0x1f4]
L0050fccc:
  _asm cmp dword ptr [ebp - 0x1f4], 0x26
  _asm jge L0050fec8
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x9c]
  _asm cmp dword ptr [ebp + eax*4 - 0x98], ecx
  _asm jle L0050fdbe
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x144]
  _asm mov dword ptr [ebp - 0x1ec], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x148]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x144], eax
  _asm mov eax, dword ptr [ebp - 0x1ec]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x148], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x98]
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x9c]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x98], eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x9c], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1e4]
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1e8]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x1e4], eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x1e8], eax
  _asm jmp L0050fcc6
L0050fdbe:
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x9c]
  _asm cmp dword ptr [ebp + eax*4 - 0x98], ecx
  _asm jne L0050fec3
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x148]
  _asm cmp dword ptr [ebp + eax*4 - 0x144], ecx
  _asm jge L0050fec3
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x144]
  _asm mov dword ptr [ebp - 0x1ec], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x148]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x144], eax
  _asm mov eax, dword ptr [ebp - 0x1ec]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x148], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x98]
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x9c]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x98], eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x9c], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1e4]
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1e8]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x1e4], eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp + ecx*4 - 0x1e8], eax
  _asm jmp L0050fcc6
L0050fec3:
  _asm jmp L0050fcc6
L0050fec8:
  _asm jmp L0050fca4
L0050fecd:
  _asm push 0x69cbb0
  _asm call FUN_00522c70
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1f0], 0
  _asm jmp L0050feef
L0050fee9:
  _asm inc dword ptr [ebp - 0x1f0]
L0050feef:
  _asm mov eax, dword ptr [ebp - 0x14c]
  _asm cmp dword ptr [ebp - 0x1f0], eax
  _asm jge L0050ffd3
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1e8]
  _asm mov dword ptr [ebp - 0x1f8], eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ee]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm push eax
  _asm push 0x69cbb0
  _asm call FUN_00522ca0
  _asm add esp, 0x1c
  _asm jmp L0050fee9
L0050ffd3:
  ;
}
