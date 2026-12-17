// MATCH: exact
// Oracle function at virtual address 0x004952d0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00645fca;
extern int DAT_0066dc37;
extern int DAT_0069cefa;

int FUN_004952d0()
{
  unsigned char local_pad[144];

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
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x519]
  _asm mov byte ptr [ebp - 0x90], al
  _asm mov dword ptr [ebp - 0x14], 0
  _asm mov dword ptr [ebp - 0x8c], 0x32
  _asm mov dword ptr [ebp - 0x88], 0x19
  _asm mov dword ptr [ebp - 0x84], 1
  _asm mov dword ptr [ebp - 0x80], 5
  _asm mov dword ptr [ebp - 0x7c], 8
  _asm mov dword ptr [ebp - 0x78], 0
  _asm mov dword ptr [ebp - 0x74], 0
  _asm mov dword ptr [ebp - 0x70], 6
  _asm mov dword ptr [ebp - 0x6c], 8
  _asm mov dword ptr [ebp - 0x68], 0xc
  _asm mov dword ptr [ebp - 0x64], 1
  _asm mov dword ptr [ebp - 0x60], 1
  _asm mov dword ptr [ebp - 0x5c], 7
  _asm mov dword ptr [ebp - 0x58], 0xa
  _asm mov dword ptr [ebp - 0x54], 0xf
  _asm mov dword ptr [ebp - 0x50], 2
  _asm mov dword ptr [ebp - 0x4c], 2
  _asm mov dword ptr [ebp - 0x48], 8
  _asm mov dword ptr [ebp - 0x44], 0xc
  _asm mov dword ptr [ebp - 0x40], 0x12
  _asm mov dword ptr [ebp - 0x3c], 3
  _asm mov dword ptr [ebp - 0x38], 3
  _asm mov dword ptr [ebp - 0x34], 9
  _asm mov dword ptr [ebp - 0x30], 0xf
  _asm mov dword ptr [ebp - 0x2c], 0x15
  _asm mov dword ptr [ebp - 0x28], 4
  _asm mov dword ptr [ebp - 0x24], 4
  _asm mov dword ptr [ebp - 0x20], 0xa
  _asm mov dword ptr [ebp - 0x1c], 0x12
  _asm mov dword ptr [ebp - 0x18], 0x19
  _asm mov dword ptr [ebp - 0x10], 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm cmp eax, -1
  _asm jne L00495435
  _asm jmp L00495774
L00495435:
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
  _asm movsx eax, byte ptr [eax + 0x6adb2e]
  _asm mov dword ptr [ebp - 4], eax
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
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x517]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xc], eax
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 2
  _asm jl L00495567
  _asm movsx eax, byte ptr DAT_00645fca
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm add eax, 0xfa0
  _asm add dword ptr [ebp - 0x10], eax
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jle L00495532
  _asm xor eax, eax
  _asm movsx ecx, byte ptr DAT_00645fca
  _asm sub ecx, dword ptr [ebp - 4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0x14], eax
  _asm cmp dword ptr [ebp - 0xc], 6
  _asm je L00495532
  _asm xor eax, eax
  _asm movsx ecx, byte ptr DAT_00645fca
  _asm sub ecx, dword ptr [ebp - 4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 3
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0x14], eax
L00495532:
  _asm movsx eax, byte ptr DAT_00645fca
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm lea ecx, [ecx*4 - 0x18]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov eax, dword ptr [ebp + eax - 0x8c]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm add dword ptr [ebp - 0x10], eax
  _asm jmp L00495594
L00495567:
  _asm movsx eax, byte ptr DAT_00645fca
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm lea ecx, [ecx*4 - 0x18]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov eax, dword ptr [ebp + eax - 0x8c]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0x10], eax
L00495594:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x576]
  _asm movsx ecx, word ptr DAT_0069cefa
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm add eax, eax
  _asm add dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 7
  _asm jle L00495629
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm lea eax, [eax*4 - 0x1c]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 8], eax
L00495629:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, 5
  _asm jge L0049568f
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049568f
  _asm mov eax, 5
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x1a]
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm add dword ptr [ebp - 0x10], eax
L0049568f:
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm add eax, eax
  _asm add dword ptr [ebp - 0x10], eax
  _asm xor ecx, ecx
  _asm mov ebx, 0x64
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm cdq
  _asm idiv ebx
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0x14], ecx
  _asm movsx eax, byte ptr DAT_00645fca
  _asm cmp eax, 2
  _asm jl L004956c8
  _asm jmp L00495754
L004956c8:
  _asm movsx eax, byte ptr [ebp - 0x90]
  _asm cmp eax, 0xb
  _asm jge L004956e4
  _asm sub dword ptr [ebp - 0x14], 0x7d0
  _asm jmp L00495754
L004956e4:
  _asm movsx eax, byte ptr [ebp - 0x90]
  _asm cmp eax, 0x1b
  _asm jge L00495700
  _asm sub dword ptr [ebp - 0x14], 0x3e8
  _asm jmp L00495754
L00495700:
  _asm movsx eax, byte ptr [ebp - 0x90]
  _asm cmp eax, 0x25
  _asm jge L0049571c
  _asm sub dword ptr [ebp - 0x14], 0x1f4
  _asm jmp L00495754
L0049571c:
  _asm movsx eax, byte ptr [ebp - 0x90]
  _asm cmp eax, 0x38
  _asm jge L00495738
  _asm sub dword ptr [ebp - 0x14], 0x12c
  _asm jmp L00495754
L00495738:
  _asm movsx eax, byte ptr [ebp - 0x90]
  _asm cmp eax, 0x62
  _asm jge L0049574d
  _asm jmp L00495754
L0049574d:
  _asm sub dword ptr [ebp - 0x14], 0x1f4
L00495754:
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x532], ax
L00495774:
  ;
}
