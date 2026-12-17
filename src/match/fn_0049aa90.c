// MATCH: exact
// Oracle function at virtual address 0x0049aa90. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern int DAT_00645dd8;
extern int DAT_0066d26a;
extern int DAT_0066d3b4;
extern int DAT_0066d40a;
extern int DAT_0066dc37;
extern int DAT_00678a00;
extern int DAT_0067d820;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_00403710();
int FUN_004087b0();
int FUN_004972e0();
int FUN_004a1b80();
int FUN_004b4010();
int FUN_0052e690();
int FUN_00531b00();
int FUN_00531b70();
int rand();
int sprintf();

int FUN_0049aa90()
{
  unsigned char local_pad[136];

  _asm mov dword ptr [ebp - 0x7c], 0
  _asm jmp L0049aaab
L0049aaa8:
  _asm inc dword ptr [ebp - 0x7c]
L0049aaab:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0x7c]
  _asm jle L0049b71a
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jl L0049aaea
  _asm jmp L0049aaa8
L0049aaea:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0xf
  _asm jne L0049ab12
  _asm jmp L0049aaa8
L0049ab12:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L0049ab3c
  _asm jmp L0049aaa8
L0049ab3c:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm jne L0049ab66
  _asm jmp L0049aaa8
L0049ab66:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8d
  _asm jne L0049ab90
  _asm jmp L0049aaa8
L0049ab90:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm jne L0049abba
  _asm jmp L0049aaa8
L0049abba:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x13
  _asm jne L0049abe2
  _asm jmp L0049aaa8
L0049abe2:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8e
  _asm jne L0049ac0c
  _asm jmp L0049aaa8
L0049ac0c:
  _asm mov eax, dword ptr [ebp + 8]
  _asm cmp dword ptr [ebp - 0x7c], eax
  _asm jne L0049ac1d
  _asm jmp L0049aaa8
L0049ac1d:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x18]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L0049ac48
  _asm jmp L0049aaa8
L0049ac48:
  _asm push 9
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx]
  _asm push eax
  _asm call FUN_00403710
  _asm add esp, 0x14
  _asm cmp eax, 1
  _asm jne L0049b715
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 4]
  _asm cmp eax, ecx
  _asm jle L0049ad12
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 4]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x78], eax
  _asm jmp L0049ad4b
L0049ad12:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm mov ecx, dword ptr [ebp - 0x7c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 4]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x78], eax
L0049ad4b:
  _asm cmp dword ptr [ebp - 0x78], 0x1f4
  _asm jle L0049ada3
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm cmp eax, 0x32
  _asm jle L0049ada3
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm cmp eax, 0x32
  _asm jle L0049ada3
  _asm jmp L0049aaa8
L0049ada3:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L0049adc9
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm jne L0049adc9
  _asm xor eax, eax
  _asm jmp L0049b721
L0049adc9:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049ae2d
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm cmp eax, ecx
  _asm jge L0049ae28
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov word ptr DAT_00645dd8, ax
  _asm mov eax, 1
  _asm jmp L0049b721
L0049ae28:
  _asm jmp L0049ae2d
L0049ae2d:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 4]
  _asm cmp eax, ecx
  _asm jle L0049b715
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx ebx, byte ptr [eax + 0x6adb34]
  _asm call rand
  _asm lea ecx, [eax*8]
  _asm sub ecx, eax
  _asm lea eax, [eax + ecx*8]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp ebx, eax
  _asm jge L0049af12
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jl L0049af12
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x16]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L0049af12
  _asm cmp dword ptr [ebp - 0x78], 0x10
  _asm jg L0049b702
L0049af12:
  _asm mov dword ptr [ebp - 4], 0
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm je L0049b130
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm mov dword ptr [ebp - 0x74], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm add eax, 0x12
  _asm mov ecx, dword ptr [ebp - 0x7c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 4], ax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm cmp eax, 0xc8
  _asm jge L0049afc2
  _asm movsx eax, word ptr DAT_0066d3b4
  _asm sub eax, 0x1f4
  _asm cmp eax, dword ptr [ebp - 0x74]
  _asm jge L0049afc2
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_004972e0
  _asm add esp, 4
L0049afc2:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm movsx ecx, word ptr DAT_00678a00
  _asm add ecx, ecx
  _asm cmp eax, ecx
  _asm jl L0049b02f
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm movsx ecx, word ptr DAT_00678a00
  _asm add ecx, ecx
  _asm sub eax, ecx
  _asm add eax, 2
  _asm mov ecx, dword ptr [ebp - 0x7c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 4], ax
L0049b02f:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm and eax, 0xfffffffe
  _asm sar eax, 0
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6811a2]
  _asm mov ecx, dword ptr [ebp - 0x7c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx], ax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm and eax, 0xfffffffe
  _asm sar eax, 0
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6811a4]
  _asm mov ecx, dword ptr [ebp - 0x7c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 2], ax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x72
  _asm je L0049b129
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x71
  _asm je L0049b129
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x3e8
  _asm jne L0049b130
L0049b129:
  _asm mov dword ptr [ebp - 4], 1
L0049b130:
  _asm cmp dword ptr [ebp - 4], 0
  _asm je L0049b610
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_004a1b80
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x70], eax
  _asm mov byte ptr [ebp - 0x6c], 1
  _asm movsx eax, word ptr [ebp - 0x6e]
  _asm lea eax, [eax + eax*4 + 0xf]
  _asm shl eax, 7
  _asm movsx ecx, word ptr [ebp - 0x70]
  _asm add ecx, 3
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0067d820
  _asm mov al, byte ptr [eax + ecx]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x78], eax
  _asm cmp dword ptr [ebp - 0x78], 0x60
  _asm jl L0049b188
  _asm cmp dword ptr [ebp - 0x78], 0x75
  _asm jle L0049b18c
L0049b188:
  _asm mov byte ptr [ebp - 0x6c], 0
L0049b18c:
  _asm movsx eax, word ptr [ebp - 0x6e]
  _asm lea eax, [eax + eax*4 - 0xf]
  _asm shl eax, 7
  _asm movsx ecx, word ptr [ebp - 0x70]
  _asm sub ecx, 3
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0067d820
  _asm mov al, byte ptr [eax + ecx]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x78], eax
  _asm cmp dword ptr [ebp - 0x78], 0x60
  _asm jl L0049b1c5
  _asm cmp dword ptr [ebp - 0x78], 0x75
  _asm jle L0049b1c9
L0049b1c5:
  _asm mov byte ptr [ebp - 0x6c], 0
L0049b1c9:
  _asm movsx eax, byte ptr [ebp - 0x6c]
  _asm test eax, eax
  _asm jne L0049b283
  _asm push -7
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_004a1b80
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x70], eax
  _asm mov byte ptr [ebp - 0x6c], 1
  _asm movsx eax, word ptr [ebp - 0x6e]
  _asm lea eax, [eax + eax*4 + 0xf]
  _asm shl eax, 7
  _asm movsx ecx, word ptr [ebp - 0x70]
  _asm add ecx, 3
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0067d820
  _asm mov al, byte ptr [eax + ecx]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x78], eax
  _asm cmp dword ptr [ebp - 0x78], 0x60
  _asm jl L0049b223
  _asm cmp dword ptr [ebp - 0x78], 0x75
  _asm jle L0049b227
L0049b223:
  _asm mov byte ptr [ebp - 0x6c], 0
L0049b227:
  _asm movsx eax, word ptr [ebp - 0x6e]
  _asm lea eax, [eax + eax*4 - 0xf]
  _asm shl eax, 7
  _asm movsx ecx, word ptr [ebp - 0x70]
  _asm sub ecx, 3
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0067d820
  _asm mov al, byte ptr [eax + ecx]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x78], eax
  _asm cmp dword ptr [ebp - 0x78], 0x60
  _asm jl L0049b260
  _asm cmp dword ptr [ebp - 0x78], 0x75
  _asm jle L0049b264
L0049b260:
  _asm mov byte ptr [ebp - 0x6c], 0
L0049b264:
  _asm movsx eax, byte ptr [ebp - 0x6c]
  _asm test eax, eax
  _asm jne L0049b283
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov word ptr DAT_00645dd8, ax
  _asm mov eax, 1
  _asm jmp L0049b721
L0049b283:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x16]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0049b44e
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov word ptr DAT_00645dd8, ax
  _asm push 0
  _asm push 0
  _asm push 0
  _asm movsx eax, word ptr DAT_00645dd8
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb20]
  _asm push eax
  _asm push 1
  _asm push 0
  _asm push 0x3d
  _asm call FUN_004b4010
  _asm add esp, 0x1c
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049b444
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 3
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm push 0xa
  _asm call FUN_0052e690
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x230a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x80], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0049b3f5
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2308
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x84], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm push 0xfb
  _asm push 1
  _asm call FUN_00531b70
  _asm add esp, 0x18
  _asm jmp L0049b444
L0049b3f5:
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm je L0049b444
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2308
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x88], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_00531b00
  _asm add esp, 0x10
L0049b444:
  _asm mov eax, 1
  _asm jmp L0049b721
L0049b44e:
  _asm mov ax, word ptr [ebp - 0x70]
  _asm mov ecx, dword ptr [ebp - 0x7c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx], ax
  _asm mov ax, word ptr [ebp - 0x6e]
  _asm mov ecx, dword ptr [ebp - 0x7c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 2], ax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x6c], 0x73
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x534]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jle L0049b4ea
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x534]
L0049b4ea:
  _asm movsx eax, word ptr DAT_00645dd8
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, 5
  _asm jle L0049b60b
  _asm movsx eax, word ptr DAT_00645dd8
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm test eax, eax
  _asm jne L0049b60b
  _asm call rand
  _asm mov ecx, eax
  _asm shl ecx, 5
  _asm sub ecx, eax
  _asm mov ebx, 0x7fff
  _asm mov eax, ecx
  _asm cdq
  _asm idiv ebx
  _asm test eax, eax
  _asm jne L0049b60b
  _asm movsx eax, word ptr DAT_00645dd8
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L0049b60b
  _asm movsx eax, word ptr DAT_00645dd8
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm je L0049b60b
  _asm movsx eax, word ptr DAT_00645dd8
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 0xa
  _asm jle L0049b60b
  _asm push 0
  _asm push 0
  _asm push 0
  _asm movsx eax, word ptr DAT_00645dd8
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb20]
  _asm push eax
  _asm push 2
  _asm push 0
  _asm push 0x3d
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0049b60b:
  _asm jmp L0049b6fd
L0049b610:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049b6fd
  _asm call rand
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea eax, [eax + ecx*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049b6fd
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 0xa
  _asm jle L0049b6fd
  _asm mov eax, dword ptr [ebp + 8]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm test eax, eax
  _asm jne L0049b6fd
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm test eax, eax
  _asm jne L0049b6fd
  _asm push 0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb20]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb20]
  _asm push eax
  _asm push 5
  _asm push 0
  _asm push 0x43
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0049b6fd:
  _asm jmp L0049b715
L0049b702:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov word ptr DAT_00645dd8, ax
  _asm mov eax, 1
  _asm jmp L0049b721
L0049b715:
  _asm jmp L0049aaa8
L0049b71a:
  _asm xor eax, eax
  _asm jmp L0049b721
L0049b721:
  ;
}
