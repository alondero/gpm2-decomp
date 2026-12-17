// MATCH: exact
// Oracle function at virtual address 0x004a0c50. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00638cf0;
extern int DAT_0066d40a;
extern int DAT_0066dc37;
extern int DAT_0067db2c;
int FUN_00405530();

int FUN_004a0c50()
{
  unsigned char local_pad[44];

  _asm mov dword ptr [ebp - 0x28], 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x82
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x19a
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm je L004a0cff
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_0067db2c
  _asm cmp eax, ecx
  _asm jne L004a0cff
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm movsx ecx, word ptr DAT_00638cf0
  _asm cmp eax, ecx
  _asm je L004a0d04
L004a0cff:
  _asm jmp L004a10b2
L004a0d04:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L004a0d20
  _asm mov dword ptr [ebp - 8], 1
  _asm jmp L004a0d27
L004a0d20:
  _asm mov dword ptr [ebp - 8], 0
L004a0d27:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, dword ptr [ebp - 8]
  _asm jle L004a0e12
  _asm mov dword ptr [ebp - 0x18], 0x17
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov dword ptr [ebp - 0x20], 0x94
  _asm mov dword ptr [ebp - 0x24], 0xb6
  _asm mov dword ptr [ebp - 0x28], 0
  _asm jmp L004a0d74
L004a0d71:
  _asm inc dword ptr [ebp - 0x28]
L004a0d74:
  _asm cmp dword ptr [ebp - 0x28], 0xdc
  _asm jge L004a0e12
  _asm mov eax, 0xb6
  _asm mov ecx, dword ptr [ebp - 0x2c]
  _asm mov cl, byte ptr [ecx]
  _asm and ecx, 0xff
  _asm sar ecx, 1
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm inc dword ptr [ebp - 0x2c]
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm cmp eax, 0xaa
  _asm jl L004a0daf
  _asm mov eax, 0xaa
L004a0daf:
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm cmp eax, 0xaa
  _asm jl L004a0dc5
  _asm mov eax, 0xaa
L004a0dc5:
  _asm mov dword ptr [ebp - 0x24], eax
  _asm push 0x40
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0x40
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov dword ptr [ebp - 0x18], eax
  _asm inc dword ptr [ebp - 0x14]
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov dword ptr [ebp - 0x24], eax
  _asm jmp L004a0d71
L004a0e12:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x19a
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm mov dword ptr [ebp - 0x18], 0x17
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov dword ptr [ebp - 0x20], 0xb6
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm mov dword ptr [ebp - 0x24], eax
  _asm mov eax, 0xb6
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x82]
  _asm and ecx, 0xff
  _asm sar ecx, 1
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x20], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov cl, byte ptr [ecx]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm sar eax, 3
  _asm add eax, 0x94
  _asm mov dword ptr [ebp - 0x24], eax
  _asm mov dword ptr [ebp - 0x28], 0
  _asm jmp L004a0ea9
L004a0ea6:
  _asm inc dword ptr [ebp - 0x28]
L004a0ea9:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x80]
  _asm cmp eax, dword ptr [ebp - 0x28]
  _asm jle L004a0f60
  _asm mov eax, 0xb6
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov cl, byte ptr [ecx]
  _asm and ecx, 0xff
  _asm sar ecx, 1
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm cmp eax, 0xaa
  _asm jl L004a0efa
  _asm mov eax, 0xaa
L004a0efa:
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm cmp eax, 0xaa
  _asm jl L004a0f10
  _asm mov eax, 0xaa
L004a0f10:
  _asm mov dword ptr [ebp - 0x20], eax
  _asm push 0x19
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0x19
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm inc eax
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov dword ptr [ebp - 0x20], eax
  _asm inc dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov dword ptr [ebp - 0x18], eax
  _asm inc dword ptr [ebp - 0x14]
  _asm jmp L004a0ea6
L004a0f60:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x82
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x19a
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, dword ptr [ebp - 8]
  _asm jle L004a10b2
  _asm mov dword ptr [ebp - 0x18], 0x17
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov dword ptr [ebp - 0x28], 0
  _asm jmp L004a0fd9
L004a0fd6:
  _asm inc dword ptr [ebp - 0x28]
L004a0fd9:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x80]
  _asm cmp eax, dword ptr [ebp - 0x28]
  _asm jle L004a10b2
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm sub eax, dword ptr [ebp - 4]
  _asm cdq
  _asm and edx, 7
  _asm add eax, edx
  _asm sar eax, 3
  _asm add eax, 0x94
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm cmp eax, 0xaa
  _asm jl L004a1043
  _asm mov eax, 0xaa
L004a1043:
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm cmp eax, 0xaa
  _asm jl L004a1059
  _asm mov eax, 0xaa
L004a1059:
  _asm mov dword ptr [ebp - 0x24], eax
  _asm push 0xe0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0xe0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov dword ptr [ebp - 0x24], eax
  _asm inc dword ptr [ebp - 0x2c]
  _asm inc dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov dword ptr [ebp - 0x18], eax
  _asm inc dword ptr [ebp - 0x14]
  _asm jmp L004a0fd6
L004a10b2:
  ;
}
