// MATCH: exact
// Oracle function at virtual address 0x00484ef0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00638cf0;
extern int DAT_00645d00;
extern int DAT_0066d26a;
extern int DAT_0066dc37;
extern int DAT_006dd4f8;
extern int DAT_00718788;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00405530();
int FUN_00407da0();
int FUN_0049d850();
int FUN_004a1f20();
int FUN_0051ef20();
int FUN_00527180();

int FUN_00484ef0()
{
  unsigned char local_pad[36];

  _asm mov dword ptr [ebp - 0x1c], 0
  _asm movsx eax, word ptr DAT_00638cf0
  _asm push eax
  _asm push 0
  _asm call FUN_004a1f20
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x18], eax
  _asm movsx eax, word ptr DAT_00638cf0
  _asm push eax
  _asm push 1
  _asm call FUN_004a1f20
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x20], eax
  _asm movsx eax, word ptr DAT_00638cf0
  _asm push eax
  _asm push 2
  _asm call FUN_004a1f20
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x24], eax
  _asm movsx eax, byte ptr DAT_00718788
  _asm test eax, eax
  _asm jle L00484f65
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L00484f65
  _asm mov byte ptr DAT_00718788, 0
L00484f65:
  _asm push 0xe6
  _asm push 0x13a
  _asm push 0
  _asm push 0
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm jmp L00484f83
L00484f80:
  _asm inc dword ptr [ebp - 0x1c]
L00484f83:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x1c]
  _asm jle L00485324
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm call FUN_0051ef20
  _asm add esp, 4
  _asm test eax, eax
  _asm je L0048531f
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm push 8
  _asm push 8
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm cmp dword ptr [ebp - 0x1c], eax
  _asm jne L00485013
  _asm mov dword ptr [ebp - 4], 0xe0
  _asm jmp L004850a4
L00485013:
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm cmp dword ptr [ebp - 0x1c], eax
  _asm jne L00485032
  _asm mov dword ptr [ebp - 4], 0xdc
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm jmp L004850a4
L00485032:
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm cmp dword ptr [ebp - 0x1c], eax
  _asm jne L00485051
  _asm mov dword ptr [ebp - 4], 0xb
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm jmp L004850a4
L00485051:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm cmp eax, ecx
  _asm jge L0048509d
  _asm mov dword ptr [ebp - 4], 0xb4
  _asm jmp L004850a4
L0048509d:
  _asm mov dword ptr [ebp - 4], 0x32
L004850a4:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 0x13
  _asm cmp eax, 0x280
  _asm jl L004850bc
  _asm mov dword ptr [ebp - 0xc], 0x26d
L004850bc:
  _asm mov eax, dword ptr [ebp - 4]
  _asm inc eax
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 0x11
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm inc eax
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 0xd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 0x11
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 0xd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm inc eax
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 0xd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 0xd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 0x11
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 0x11
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 0xc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 0x11
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm inc eax
  _asm push eax
  _asm call FUN_00407da0
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm mov dword ptr [ebp - 8], eax
  _asm cmp dword ptr [ebp - 8], 0xa
  _asm jge L00485190
  _asm add dword ptr [ebp - 0xc], 4
L00485190:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm jmp L0048531f
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L00485234
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm je L00485234
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x86
  _asm jne L0048526a
L00485234:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 7
  _asm push eax
  _asm push 0x718884
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0048531f
L0048526a:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L004852ee
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, 9
  _asm jge L004852a1
  _asm add dword ptr [ebp - 0xc], 4
L004852a1:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm jmp L0048531f
L004852ee:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, 3
  _asm push eax
  _asm push 0x718888
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0048531f:
  _asm jmp L00484f80
L00485324:
  ;
}
