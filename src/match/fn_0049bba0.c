// MATCH: exact
// Oracle function at virtual address 0x0049bba0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern int DAT_00645fca;
extern int DAT_0066d188;
extern int DAT_0066d3b4;
extern int DAT_0066dc37;
extern int DAT_0066e508;
extern int DAT_0067d830;
int FUN_00456dc0();
int FUN_00482840();
int FUN_00487130();
int FUN_0049d1f0();
int FUN_0049d290();
int FUN_0049d3a0();
int FUN_0049d630();
int FUN_004b4010();
int FUN_005115b0();
int FUN_005126f0();
int FUN_0051f7e0();
int FUN_0051f8a0();
int FUN_00527180();
int FUN_00528070();
int FUN_0052a910();
int FUN_005329d0();
int rand();

int FUN_0049bba0()
{
  unsigned char local_pad[52];

  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov dword ptr [ebp - 0x28], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 8], eax
  _asm mov dword ptr [ebp - 0x18], 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x511]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm add eax, ecx
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x517
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm add eax, 0x6b4780
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, -1
  _asm jne L0049bc78
  _asm jmp L0049d11a
L0049bc78:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_0049d3a0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x18], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x72]
  _asm sub eax, 0x17
  _asm mov byte ptr [ebp - 0x10], al
  _asm movsx eax, byte ptr [ebp - 0x10]
  _asm test eax, eax
  _asm jle L0049bd68
  _asm call rand
  _asm lea ecx, [eax + eax*2]
  _asm shl ecx, 3
  _asm sub ecx, eax
  _asm mov ebx, 0x7fff
  _asm mov eax, ecx
  _asm cdq
  _asm idiv ebx
  _asm movsx ecx, byte ptr [ebp - 0x10]
  _asm cmp eax, ecx
  _asm jge L0049bce4
  _asm inc dword ptr [ebp - 0x18]
L0049bce4:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [eax + ecx + 0x5a1]
  _asm and ecx, 0xff
  _asm mov ebx, 0xa
  _asm movsx eax, byte ptr [ebp - 0x10]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm inc ecx
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov edx, eax
  _asm shl eax, 9
  _asm add eax, edx
  _asm add eax, edx
  _asm lea eax, [eax + eax*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + edx + 0x5a1], cl
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0052a910
  _asm add esp, 4
  _asm cmp eax, 2
  _asm jne L0049bd63
  _asm push 0
  _asm push 0x76
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049bd63:
  _asm jmp L0049bed3
L0049bd68:
  _asm movsx eax, byte ptr [ebp - 0x10]
  _asm test eax, eax
  _asm jge L0049be42
  _asm mov eax, 0x17
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, byte ptr [ecx + edx + 0x72]
  _asm sub eax, ecx
  _asm mov byte ptr [ebp - 0x10], al
  _asm call rand
  _asm lea ecx, [eax + eax*2]
  _asm shl ecx, 3
  _asm sub ecx, eax
  _asm mov ebx, 0x7fff
  _asm mov eax, ecx
  _asm cdq
  _asm idiv ebx
  _asm movsx ecx, byte ptr [ebp - 0x10]
  _asm cmp eax, ecx
  _asm jge L0049bdbf
  _asm sar dword ptr [ebp - 0x18], 1
L0049bdbf:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [eax + ecx + 0x5a1]
  _asm and ecx, 0xff
  _asm mov ebx, 0xc
  _asm movsx eax, byte ptr [ebp - 0x10]
  _asm cdq
  _asm idiv ebx
  _asm sub ecx, eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov edx, eax
  _asm shl eax, 9
  _asm add eax, edx
  _asm add eax, edx
  _asm lea eax, [eax + eax*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + edx + 0x5a1], cl
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0052a910
  _asm add esp, 4
  _asm cmp eax, -2
  _asm jne L0049be3d
  _asm push 0
  _asm push 0x77
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049be3d:
  _asm jmp L0049bed3
L0049be42:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a1]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jle L0049be8d
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x5a1]
  _asm jmp L0049bed3
L0049be8d:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a1]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jge L0049bed3
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm inc byte ptr [eax + ecx + 0x5a1]
L0049bed3:
  _asm call FUN_00487130
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov cl, byte ptr [ecx]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm je L0049bf08
  _asm push 0
  _asm push 0x79
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049bf08:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a1]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4 - 0x1f4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x5a4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x5a2], ax
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 2
  _asm jl L0049bfc2
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a1]
  _asm and eax, 0xff
  _asm cmp eax, 0x5b
  _asm jle L0049bfc2
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x5a1]
L0049bfc2:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a1]
  _asm and eax, 0xff
  _asm cmp eax, 0x78
  _asm jl L0049bffa
  _asm push 3
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
L0049bffa:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a1]
  _asm and eax, 0xff
  _asm cmp eax, 0x50
  _asm jg L0049c032
  _asm push 0xc
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
L0049c032:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm test eax, eax
  _asm jl L0049c342
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049c08b
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jle L0049c342
L0049c08b:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm movsx eax, byte ptr [eax + 2]
  _asm cmp eax, dword ptr [ebp - 0x18]
  _asm jge L0049c11c
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov byte ptr [eax + 2], 0
  _asm call rand
  _asm movsx ecx, word ptr DAT_0066d3b4
  _asm sub ecx, 4
  _asm imul eax, ecx
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add eax, 2
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x50e], ax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x50d], 0x64
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov byte ptr [eax + 0x647460], 3
  _asm push 0
  _asm push 0x68
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
  _asm jmp L0049c12c
L0049c11c:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm movsx eax, byte ptr [eax + 2]
  _asm sub eax, dword ptr [ebp - 0x18]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov byte ptr [ecx + 2], al
L0049c12c:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm movsx eax, byte ptr [eax + 2]
  _asm cmp eax, 0xa
  _asm jge L0049c1ab
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049c1ab
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm jne L0049c1ab
  _asm push 0
  _asm push 0
  _asm push 0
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
  _asm push 0xc
  _asm push 0
  _asm push 0x42
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0049c1ab:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm inc byte ptr [eax + 1]
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm test eax, eax
  _asm jle L0049c342
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x7e]
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x70]
  _asm sub eax, 0x17
  _asm mov byte ptr [ebp - 0x10], al
  _asm movsx eax, byte ptr [ebp - 0x10]
  _asm test eax, eax
  _asm jle L0049c258
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm movsx ecx, byte ptr [ebp - 0x10]
  _asm cmp eax, ecx
  _asm jge L0049c253
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x7e]
L0049c253:
  _asm jmp L0049c2c3
L0049c258:
  _asm movsx eax, byte ptr [ebp - 0x10]
  _asm test eax, eax
  _asm jge L0049c2c3
  _asm mov eax, 0x17
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, byte ptr [ecx + edx + 0x70]
  _asm sub eax, ecx
  _asm mov byte ptr [ebp - 0x10], al
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm movsx ecx, byte ptr [ebp - 0x10]
  _asm cmp eax, ecx
  _asm jge L0049c2c3
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm inc byte ptr [eax + ecx + 0x7e]
L0049c2c3:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 2
  _asm jge L0049c342
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0049c342
  _asm push 0
  _asm push 0x78
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049c342:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm test eax, eax
  _asm jg L0049c4f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L0049c4f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm je L0049c4f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x86
  _asm je L0049c4f0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049c423
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x1e]
  _asm cmp eax, ecx
  _asm jl L0049c433
L0049c423:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L0049c4f0
L0049c433:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x7e], 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 6], 0x82
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov byte ptr [eax + 0x647460], 2
  _asm push 0
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
  _asm push 1
  _asm push 0xffff
  _asm call FUN_00482840
  _asm add esp, 8
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0049c4f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm push eax
  _asm push 0x70
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm push 1
  _asm call FUN_005329d0
  _asm add esp, 0x14
L0049c4f0:
  _asm mov dword ptr [ebp - 0x24], 0
  _asm jmp L0049c4ff
L0049c4fc:
  _asm inc dword ptr [ebp - 0x24]
L0049c4ff:
  _asm cmp dword ptr [ebp - 0x24], 0x13
  _asm jge L0049c7a4
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm call FUN_005115b0
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0049c77e
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, dword ptr [ebp - 0x28]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*2]
  _asm mov ecx, dword ptr [ebp - 8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm add eax, 0x6b4780
  _asm add eax, 0x2e
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov dword ptr [ebp - 0x18], 0
  _asm cmp dword ptr [ebp - 0x24], 7
  _asm jg L0049c5d3
  _asm push 2
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049c5ce
  _asm mov dword ptr [ebp - 0x18], 1
  _asm call rand
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, eax
  _asm lea eax, [ecx + ecx*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov ecx, 0x64
  _asm mov edx, dword ptr [ebp - 0x2c]
  _asm lea edx, [edx + edx*2]
  _asm add edx, edx
  _asm sub ecx, edx
  _asm cmp eax, ecx
  _asm jge L0049c5ce
  _asm mov dword ptr [ebp - 0x18], 2
L0049c5ce:
  _asm jmp L0049c5ff
L0049c5d3:
  _asm cmp dword ptr [ebp - 0x24], 0xb
  _asm jl L0049c5ff
  _asm call rand
  _asm lea ecx, [eax + eax*2]
  _asm lea eax, [eax + ecx*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049c5ff
  _asm mov dword ptr [ebp - 0x18], 1
L0049c5ff:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm movsx eax, word ptr [eax]
  _asm sub eax, dword ptr [ebp - 0x18]
  _asm test eax, eax
  _asm jg L0049c6d2
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm je L0049c672
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add eax, 0x14
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx], ax
  _asm jmp L0049c6cd
L0049c672:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov word ptr [eax], 0
  _asm push 4
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
  _asm push 0
  _asm push 0
  _asm push 0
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
  _asm push 9
  _asm push 0
  _asm push 0x42
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0049c6cd:
  _asm jmp L0049c77e
L0049c6d2:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm movsx eax, word ptr [eax]
  _asm sub eax, dword ptr [ebp - 0x18]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx], ax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm movsx eax, word ptr [eax]
  _asm cmp eax, 0x19
  _asm jge L0049c77e
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0049c77e
  _asm cmp dword ptr [ebp - 0x24], 7
  _asm jg L0049c754
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm push 0x74
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
  _asm jmp L0049c77e
L0049c754:
  _asm cmp dword ptr [ebp - 0x24], 0xb
  _asm jl L0049c77e
  _asm cmp dword ptr [ebp - 0x24], 0x13
  _asm jge L0049c77e
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm push 0x74
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049c77e:
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm inc byte ptr [eax + ecx + 0x6b47d6]
  _asm jmp L0049c4fc
L0049c7a4:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0049d630
  _asm add esp, 4
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L0049c853
  _asm push 1
  _asm push 0x18
  _asm call FUN_00482840
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0049c853
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, 1
  _asm jl L0049c853
  _asm push 0
  _asm push 0x1c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00528070
  _asm add esp, 0xc
L0049c853:
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm je L0049cafe
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x30], eax
  _asm jmp L0049ca68
L0049c8a4:
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 1
  _asm jg L0049c95c
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049c95c
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jge L0049c940
  _asm call FUN_00487130
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x511]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr [ebp + 8]
  _asm mov ebx, edx
  _asm shl edx, 9
  _asm add edx, ebx
  _asm add edx, ebx
  _asm lea edx, [edx + edx*2]
  _asm add ecx, edx
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x517], al
  _asm jmp L0049c95c
L0049c940:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 1
L0049c95c:
  _asm jmp L0049ca77
L0049c961:
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 1
  _asm jle L0049ca19
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049ca19
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jge L0049c9fd
  _asm call FUN_00487130
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x511]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr [ebp + 8]
  _asm mov ebx, edx
  _asm shl edx, 9
  _asm add edx, ebx
  _asm add edx, ebx
  _asm lea edx, [edx + edx*2]
  _asm add ecx, edx
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x517], al
  _asm jmp L0049ca19
L0049c9fd:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 1
L0049ca19:
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 2
  _asm jne L0049ca5e
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L0049ca5e
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 0
L0049ca5e:
  _asm jmp L0049ca77
  _asm jmp L0049ca77
L0049ca68:
  _asm cmp dword ptr [ebp - 0x30], 6
  _asm je L0049c8a4
  _asm jmp L0049c961
L0049ca77:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm movsx eax, byte ptr [eax + 2]
  _asm cmp eax, 0xa
  _asm jg L0049caa3
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 1
L0049caa3:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 2
  _asm jg L0049caf9
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049caf9
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 1
L0049caf9:
  _asm jmp L0049cc9d
L0049cafe:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm movsx eax, byte ptr [eax + 2]
  _asm cmp eax, 0xa
  _asm jg L0049cb2b
  _asm push 0
  _asm push 0x65
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049cb2b:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 2
  _asm jg L0049cb82
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049cb82
  _asm push 0
  _asm push 0x66
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049cb82:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f8a0
  _asm add esp, 4
  _asm movsx eax, al
  _asm cmp eax, 1
  _asm jne L0049cbf2
  _asm push 0xc
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
  _asm push 0
  _asm push 0
  _asm push 0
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
  _asm push 9
  _asm push 0
  _asm push 0x42
  _asm call FUN_004b4010
  _asm add esp, 0x1c
  _asm jmp L0049cc9d
L0049cbf2:
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 2
  _asm jle L0049cc9d
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0049cc9d
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x34], eax
  _asm jmp L0049cc8e
  _asm jmp L0049cc9d
L0049cc31:
  _asm push 0xc
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
  _asm push 0
  _asm push 0
  _asm push 0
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
  _asm push 9
  _asm push 0
  _asm push 0x42
  _asm call FUN_004b4010
  _asm add esp, 0x1c
  _asm jmp L0049cc9d
  _asm jmp L0049cc9d
L0049cc8e:
  _asm cmp dword ptr [ebp - 0x34], 6
  _asm je L0049cc9d
  _asm jmp L0049cc31
L0049cc9d:
  _asm movsx eax, word ptr DAT_0067d830
  _asm cmp eax, 0xb
  _asm jle L0049cef9
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 0x2f
  _asm jle L0049cef9
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm movsx eax, word ptr [eax + 0x69def2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm call FUN_0049d1f0
  _asm add esp, 0xc
  _asm test eax, eax
  _asm jne L0049cdfd
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0049cd5c
  _asm call rand
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm je L0049cda0
L0049cd5c:
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0049cdfd
  _asm call rand
  _asm lea ecx, [eax + eax*4]
  _asm lea eax, [eax + ecx*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L0049cdfd
L0049cda0:
  _asm push 9
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 0x20
  _asm push 0
  _asm push 0
  _asm push 0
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
  _asm push 0xb
  _asm push 0
  _asm push 0x45
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0049cdfd:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm call FUN_0049d290
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L0049cef9
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0049ce5b
  _asm call rand
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm je L0049ce9c
L0049ce5b:
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0049cef9
  _asm call rand
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L0049cef9
L0049ce9c:
  _asm push 0x47
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 0x40
  _asm push 0
  _asm push 0
  _asm push 0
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
  _asm push 0xc
  _asm push 0
  _asm push 0x45
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0049cef9:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066d188
  _asm sub ecx, 0x15
  _asm cmp eax, ecx
  _asm jne L0049cfd0
  _asm movsx eax, word ptr DAT_0067d830
  _asm cmp eax, 0xe
  _asm jle L0049cfd0
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax + 2]
  _asm and eax, 0xff
  _asm add eax, eax
  _asm add eax, 0x1a
  _asm mov dword ptr [ebp - 0x20], eax
  _asm call rand
  _asm imul eax, dword ptr [ebp - 0x20]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L0049cfd0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x535]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 4]
  _asm movsx ecx, word ptr [ecx + 0x2a]
  _asm cmp eax, ecx
  _asm jne L0049cfd0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm dec byte ptr [eax + ecx + 0x535]
  _asm push 0
  _asm push 0x75
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005126f0
  _asm add esp, 0x10
L0049cfd0:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 4
  _asm je L0049d11a
  _asm mov dword ptr [ebp - 0x18], 0
  _asm mov eax, dword ptr [ebp - 4]
  _asm movsx eax, word ptr [eax + 0x16]
  _asm test eax, eax
  _asm je L0049d005
  _asm mov eax, dword ptr [ebp - 4]
  _asm movsx eax, word ptr [eax + 0x18]
  _asm test eax, eax
  _asm jne L0049d019
L0049d005:
  _asm mov dword ptr [ebp - 0x18], 0x11
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 0x80
L0049d019:
  _asm mov eax, dword ptr [ebp - 4]
  _asm movsx eax, word ptr [eax + 0x1a]
  _asm mov dword ptr [ebp - 0x14], eax
  _asm cmp dword ptr [ebp - 0x14], -0x5a
  _asm jge L0049d034
  _asm mov dword ptr [ebp - 0x14], 0xb4
L0049d034:
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm jge L0049d045
  _asm mov dword ptr [ebp - 0x14], 0
L0049d045:
  _asm cmp dword ptr [ebp - 0x14], 0xa
  _asm jge L0049d065
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 4
  _asm mov dword ptr [ebp - 0x18], 0xc
  _asm jmp L0049d083
L0049d065:
  _asm cmp dword ptr [ebp - 0x14], 0xaa
  _asm jle L0049d083
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 8
  _asm mov dword ptr [ebp - 0x18], 0xc
L0049d083:
  _asm mov eax, dword ptr [ebp - 4]
  _asm movsx eax, word ptr [eax + 0x2c]
  _asm cmp eax, 0x50
  _asm jle L0049d0a9
  _asm mov dword ptr [ebp - 0x18], 0xc
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 2
  _asm jmp L0049d0ca
L0049d0a9:
  _asm mov eax, dword ptr [ebp - 4]
  _asm movsx eax, word ptr [eax + 0x2c]
  _asm cmp eax, 0x1e
  _asm jge L0049d0ca
  _asm mov dword ptr [ebp - 0x18], 0xc
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 2
L0049d0ca:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm test eax, eax
  _asm jne L0049d100
  _asm mov eax, dword ptr [ebp - 4]
  _asm or dword ptr [eax + 0x84], 0x100
  _asm mov dword ptr [ebp - 0x18], 2
L0049d100:
  _asm cmp dword ptr [ebp - 0x18], 0
  _asm je L0049d11a
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0051f7e0
  _asm add esp, 8
L0049d11a:
  ;
}
