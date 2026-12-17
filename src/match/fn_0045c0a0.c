// MATCH: exact
// Oracle function at virtual address 0x0045c0a0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_0066d16a;
extern int DAT_0069cefa;
extern int DAT_006ac4d3;
extern int DAT_006adb1e;
extern int DAT_00715f83;
extern int DAT_00715f84;
extern int DAT_00715f85;
extern int DAT_00715f86;
extern int DAT_00715f87;
extern int DAT_00715f8b;
extern int DAT_00715f8c;
extern int DAT_00715f8d;
extern int DAT_00715f8e;
extern int DAT_00715f91;
extern int DAT_00715f92;
int FUN_004417d0();
int FUN_00456dc0();
int FUN_00457d80();
int FUN_0046d020();
int FUN_0049d640();
int FUN_004ce400();
int FUN_004d1cb0();
int FUN_004d1d60();
int FUN_004e26c0();
int FUN_004e2760();
int FUN_005235a0();

int FUN_0045c0a0()
{
  unsigned char local_pad[228];

  _asm mov dword ptr [ebp - 0x10], 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f8e
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 8], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f8d
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add dword ptr [ebp - 8], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f8b
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 8], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f91
  _asm lea eax, [eax + eax*2]
  _asm add dword ptr [ebp - 8], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f8c
  _asm add dword ptr [ebp - 8], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f92
  _asm add dword ptr [ebp - 8], eax
  _asm mov dword ptr [ebp - 0xdc], 0
  _asm jmp L0045c116
L0045c110:
  _asm inc dword ptr [ebp - 0xdc]
L0045c116:
  _asm cmp dword ptr [ebp - 0xdc], 0xd
  _asm jge L0045d3d3
  _asm mov dword ptr [ebp - 0xe4], 0
  _asm jmp L0045c138
L0045c132:
  _asm inc dword ptr [ebp - 0xe4]
L0045c138:
  _asm cmp dword ptr [ebp - 0xe4], 3
  _asm jge L0045d3ce
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0xe4]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea edi, [ebp - 0xa8]
  _asm lea esi, [eax + ecx + 0x6b4780]
  _asm mov ecx, 0x24
  _asm rep movsd
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0xe4]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm add eax, 0x6b4780
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov dword ptr [ebp - 0xd8], 0
  _asm jmp L0045c1b1
L0045c1ab:
  _asm inc dword ptr [ebp - 0xd8]
L0045c1b1:
  _asm cmp dword ptr [ebp - 0xd8], 0x13
  _asm jge L0045c2cc
  _asm push 2
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0xb8], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, dword ptr [ebp - 0xd8]
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0xb8]
  _asm je L0045c2c7
  _asm mov dword ptr [ebp - 0xc8], 0
  _asm jmp L0045c23a
L0045c234:
  _asm inc dword ptr [ebp - 0xc8]
L0045c23a:
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0xc8]
  _asm jle L0045c2a1
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0xc8]
  _asm mov ecx, dword ptr [ebp - 0xd8]
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0xc8]
  _asm je L0045c29c
  _asm jmp L0045c2a1
L0045c29c:
  _asm jmp L0045c234
L0045c2a1:
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
L0045c2c7:
  _asm jmp L0045c1ab
L0045c2cc:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr [ebp - 0xe4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea eax, [eax + ecx*4]
  _asm add eax, 0x6907e0
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov dword ptr [eax + 0x84], 0
  _asm mov dword ptr [ebp - 0x24], 0
  _asm mov eax, dword ptr [ebp - 0xdc]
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
  _asm mov dword ptr [ebp - 0x18], eax
  _asm cmp dword ptr [ebp - 0x18], 0x2c6
  _asm jge L0045c36f
  _asm mov eax, 0x2c6
  _asm sub eax, dword ptr [ebp - 0x18]
  _asm mov ecx, 3
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0x18], eax
L0045c36f:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x23
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0xc0], eax
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm mov ecx, eax
  _asm shl eax, 5
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp - 0xc0], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb44]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb3c]
  _asm and ecx, 0xff
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb48]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69df02]
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb48]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm je L0045c497
  _asm sub dword ptr [ebp - 0xc0], 0x14
L0045c497:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045c4f6
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ec06]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0045c4f6
  _asm sub dword ptr [ebp - 0xc0], 0xfa
L0045c4f6:
  _asm movsx eax, word ptr DAT_0069cefa
  _asm add eax, 0x64
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm movsx ecx, word ptr [ecx + 0x74]
  _asm cmp eax, ecx
  _asm jge L0045c54a
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm movsx ecx, word ptr [ecx + 0x74]
  _asm movsx edx, word ptr DAT_0069cefa
  _asm add edx, 0x64
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm shl ecx, 2
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
  _asm jns L0045c54a
  _asm mov dword ptr [ebp - 0xc0], 0x2328
L0045c54a:
  _asm xor eax, eax
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00715f86
  _asm mov edx, dword ptr [ebp - 0xd4]
  _asm mov dl, byte ptr [edx + 6]
  _asm and edx, 0xff
  _asm sub ecx, edx
  _asm add ecx, ecx
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
  _asm xor eax, eax
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00715f85
  _asm mov edx, dword ptr [ebp - 0xd4]
  _asm mov dl, byte ptr [edx + 5]
  _asm and edx, 0xff
  _asm sub ecx, edx
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 4
  _asm je L0045c5f1
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f052]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm add eax, 0x1f4
  _asm add dword ptr [ebp - 0xc0], eax
L0045c5f1:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045c7be
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov byte ptr [eax + 0x8d], 0
  _asm cmp dword ptr [ebp + 8], 0
  _asm je L0045c797
  _asm cmp dword ptr [ebp - 0xc], -1
  _asm je L0045c797
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2c]
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm mov dword ptr [ebp - 0xd8], 0
  _asm jmp L0045c671
L0045c66b:
  _asm inc dword ptr [ebp - 0xd8]
L0045c671:
  _asm cmp dword ptr [ebp - 0xd8], 4
  _asm jge L0045c797
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006ac4d3
  _asm push eax
  _asm call FUN_004d1cb0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xb0], eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + ecx + 0x89]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0xb0]
  _asm jle L0045c71d
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + ecx + 0x89]
  _asm and eax, 0xff
  _asm xor ecx, ecx
  _asm mov cl, byte ptr [ebp - 0xb0]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov cl, byte ptr [ecx + 0x8d]
  _asm and ecx, 0xff
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov byte ptr [ecx + 0x8d], al
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm or dword ptr [eax + 0x84], 0x800
  _asm jmp L0045c792
L0045c71d:
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + ecx + 0x89]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0xb0]
  _asm jge L0045c792
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm mov ecx, dword ptr [ebp - 0xd8]
  _asm mov edx, dword ptr [ebp - 0xd4]
  _asm mov cl, byte ptr [ecx + edx + 0x89]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov cl, byte ptr [ecx + 0x8d]
  _asm and ecx, 0xff
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov byte ptr [ecx + 0x8d], al
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm or dword ptr [eax + 0x84], 0x800
L0045c792:
  _asm jmp L0045c66b
L0045c797:
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov cl, byte ptr [ecx + 0x8d]
  _asm and ecx, 0xff
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
L0045c7be:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045c930
  _asm mov dword ptr [ebp - 0xd8], 0
  _asm jmp L0045c7fe
L0045c7f8:
  _asm inc dword ptr [ebp - 0xd8]
L0045c7fe:
  _asm cmp dword ptr [ebp - 0xd8], 0x13
  _asm jge L0045c859
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + ecx + 0x56]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0045c854
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_004ce400
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0045c854
  _asm sub dword ptr [ebp - 0xc0], 0x3c
L0045c854:
  _asm jmp L0045c7f8
L0045c859:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f62a]
  _asm and eax, 0xffff
  _asm cmp eax, 0x12c
  _asm jge L0045c8c4
  _asm xor ecx, ecx
  _asm mov eax, 0x12c
  _asm mov edx, dword ptr [ebp - 0xdc]
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov dx, word ptr [edx*4 + 0x69f62a]
  _asm and edx, 0xffff
  _asm sub eax, edx
  _asm cdq
  _asm sub eax, edx
  _asm sar eax, 1
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0xc0], ecx
L0045c8c4:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f62c]
  _asm and eax, 0xffff
  _asm cmp eax, 0x64
  _asm jge L0045c930
  _asm xor ecx, ecx
  _asm mov eax, 0x64
  _asm mov edx, dword ptr [ebp - 0xdc]
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm mov dx, word ptr [edx*4 + 0x69f62c]
  _asm and edx, 0xffff
  _asm sub eax, edx
  _asm lea eax, [eax + eax*2]
  _asm cdq
  _asm sub eax, edx
  _asm sar eax, 1
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0xc0], ecx
L0045c930:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm movsx eax, word ptr [eax + 0x69df06]
  _asm mov dword ptr [ebp - 4], eax
  _asm xor eax, eax
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00715f86
  _asm mov edx, dword ptr [ebp - 0xd4]
  _asm mov dl, byte ptr [edx + 6]
  _asm and edx, 0xff
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 4
  _asm je L0045c9cd
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f052]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x1f4
  _asm add dword ptr [ebp - 4], eax
L0045c9cd:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 0x20
  _asm je L0045ca23
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 0x40
  _asm jne L0045ca23
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f055]
  _asm and eax, 0xff
  _asm add eax, 0x32
  _asm add dword ptr [ebp - 4], eax
L0045ca23:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 0x40
  _asm je L0045ca70
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f056]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0xa
  _asm cdq
  _asm idiv ecx
  _asm add eax, 0x7d
  _asm add dword ptr [ebp - 4], eax
L0045ca70:
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm mov dword ptr [ebp - 0xac], 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f87
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov cl, byte ptr [ecx + 8]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*2 + 3]
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0xb4], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f83
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov cl, byte ptr [ecx + 3]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm lea eax, [eax*2 + 2]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0xb4], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00715f84
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov cl, byte ptr [ecx + 4]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm lea eax, [eax*4 + 4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0xb4], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045cb6a
  _asm cmp dword ptr [ebp + 8], 0
  _asm je L0045cb6a
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm jl L0045cb6a
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb34]
  _asm cmp eax, 2
  _asm jge L0045cb6a
  _asm add dword ptr [ebp - 0xb4], 0x1f4
L0045cb6a:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 8
  _asm je L0045cbb5
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f053]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
L0045cbb5:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 0x80
  _asm je L0045cc01
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f057]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
L0045cc01:
  _asm mov dword ptr [ebp - 0x14], 0
  _asm mov dword ptr [ebp - 0xbc], 0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xe]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm add dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xd]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xb]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0x11]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2]
  _asm add dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xc]
  _asm and eax, 0xff
  _asm add dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0x12]
  _asm and eax, 0xff
  _asm add dword ptr [ebp - 0x14], eax
  _asm xor eax, eax
  _asm mov ecx, 5
  _asm mov edx, dword ptr [ebp - 0xd4]
  _asm mov dl, byte ptr [edx + 0xf]
  _asm and edx, 0xff
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xe]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm add dword ptr [ebp - 0xbc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xd]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add dword ptr [ebp - 0xbc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xb]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0xbc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0x11]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2]
  _asm add dword ptr [ebp - 0xbc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0xc]
  _asm and eax, 0xff
  _asm add dword ptr [ebp - 0xbc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov al, byte ptr [eax + 0x12]
  _asm and eax, 0xff
  _asm add dword ptr [ebp - 0xbc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x7a]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_006adb1e
  _asm cmp eax, ecx
  _asm je L0045cd68
  _asm sub dword ptr [ebp - 0x14], 0x32
  _asm sub dword ptr [ebp - 0xbc], 0x32
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm or dword ptr [eax + 0x84], 1
L0045cd68:
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm neg eax
  _asm cdq
  _asm idiv dword ptr [ebp - 8]
  _asm add eax, 0x3e8
  _asm mov dword ptr [ebp - 0xe0], eax
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm jle L0045cda1
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm add dword ptr [ebp - 0xb4], eax
L0045cda1:
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm neg eax
  _asm cdq
  _asm idiv dword ptr [ebp - 8]
  _asm add eax, 0x3e8
  _asm mov dword ptr [ebp - 0xe0], eax
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm jle L0045cddd
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm add dword ptr [ebp - 0xac], eax
L0045cddd:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x1a]
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm movsx eax, word ptr DAT_0066d16a
  _asm push eax
  _asm call FUN_004d1d60
  _asm add esp, 4
  _asm mov ebx, eax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm call FUN_00457d80
  _asm add esp, 4
  _asm cmp ebx, eax
  _asm jne L0045ce1b
  _asm jmp L0045ce25
L0045ce1b:
  _asm sub dword ptr [ebp - 0xc0], 0x2bc
L0045ce25:
  _asm cmp dword ptr [ebp - 0xc8], -0x5a
  _asm jge L0045ce3c
  _asm mov dword ptr [ebp - 0xc8], 0xb4
L0045ce3c:
  _asm cmp dword ptr [ebp - 0xc8], 0
  _asm jge L0045ce53
  _asm mov dword ptr [ebp - 0xc8], 0
L0045ce53:
  _asm cmp dword ptr [ebp - 0xc8], 0xa
  _asm jge L0045ce72
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm or dword ptr [eax + 0x84], 4
  _asm jmp L0045cf6d
L0045ce72:
  _asm cmp dword ptr [ebp - 0xc8], 0x5a
  _asm jge L0045cedc
  _asm mov eax, 0x5a
  _asm sub eax, dword ptr [ebp - 0xc8]
  _asm mov ecx, 7
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov ecx, 0x50
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0xb4], eax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov ecx, 0x50
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 4], eax
  _asm jmp L0045cf6d
L0045cedc:
  _asm cmp dword ptr [ebp - 0xc8], 0xaa
  _asm jle L0045cefe
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm or dword ptr [eax + 0x84], 8
  _asm jmp L0045cf6d
L0045cefe:
  _asm cmp dword ptr [ebp - 0xc8], 0x5a
  _asm jle L0045cf6d
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm mov ecx, 7
  _asm sub eax, 0x5a
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm xor ecx, ecx
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm mov edx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [edx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, edx
  _asm mov ebx, 0x50
  _asm cdq
  _asm idiv ebx
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 0xb4], ecx
  _asm xor ecx, ecx
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm mov edx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [edx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, edx
  _asm mov ebx, 0x50
  _asm cdq
  _asm idiv ebx
  _asm sub ecx, eax
  _asm neg ecx
  _asm sub dword ptr [ebp - 4], ecx
L0045cf6d:
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0045d1ed
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_004e26c0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x2c]
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm cmp dword ptr [ebp - 0xcc], eax
  _asm jle L0045d001
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm sub eax, dword ptr [ebp - 0xc8]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm mov ecx, 0x12c
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0xb4], eax
  _asm jmp L0045d027
L0045d001:
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm sub eax, dword ptr [ebp - 0xcc]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm mov ecx, 0x12c
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0xb4], eax
L0045d027:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x76]
  _asm test eax, eax
  _asm jle L0045d0c2
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx ebx, word ptr [eax + 0x72]
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_0046d020
  _asm add esp, 8
  _asm sub ebx, eax
  _asm mov dword ptr [ebp - 0xcc], ebx
  _asm cmp dword ptr [ebp - 0xcc], 0
  _asm jle L0045d093
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x1e
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr [ebp - 0xb4], eax
  _asm jmp L0045d0c2
L0045d093:
  _asm cmp dword ptr [ebp - 0xcc], 0
  _asm jge L0045d0c2
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x1e
  _asm cdq
  _asm idiv ecx
  _asm neg eax
  _asm add dword ptr [ebp - 0xb4], eax
L0045d0c2:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x16]
  _asm push eax
  _asm push 0
  _asm call FUN_0049d640
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xc4], eax
  _asm xor eax, eax
  _asm movsx ecx, word ptr [ebp - 0xc2]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
  _asm movsx eax, word ptr [ebp - 0xc4]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0xc0], eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_004e2760
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xc8], eax
  _asm cmp dword ptr [ebp - 0xc8], 0
  _asm jle L0045d15e
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xc8]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 3
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
L0045d15e:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x74]
  _asm cmp eax, 0x29e
  _asm jle L0045d198
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm movsx ecx, word ptr [ecx + 0x74]
  _asm lea ecx, [ecx*4 - 0xa78]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xc0], eax
  _asm jmp L0045d1c9
L0045d198:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x74]
  _asm cmp eax, 0x29e
  _asm jge L0045d1c9
  _asm mov eax, 0x29e
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm movsx ecx, word ptr [ecx + 0x74]
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm add dword ptr [ebp - 0xc0], eax
L0045d1c9:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm movsx eax, word ptr [eax + 0x7a]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_006adb1e
  _asm cmp eax, ecx
  _asm je L0045d1ed
  _asm sub dword ptr [ebp - 0xc0], 0x3e8
L0045d1ed:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 0x10
  _asm je L0045d272
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f054]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f054]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xac], eax
L0045d272:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test al, 1
  _asm je L0045d2c3
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f050]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm add ecx, 0x64
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
L0045d2c3:
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm mov ax, word ptr [eax + 0x14]
  _asm and eax, 0xffff
  _asm test ah, 1
  _asm je L0045d318
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f058]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, ecx
  _asm add ecx, 0x12c
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
L0045d318:
  _asm cmp dword ptr [ebp - 0xb4], 0
  _asm jge L0045d32f
  _asm mov dword ptr [ebp - 0xb4], 0
L0045d32f:
  _asm lea esi, [ebp - 0xa8]
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0xe4]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea edi, [eax + ecx + 0x6b4780]
  _asm mov ecx, 0x24
  _asm rep movsd
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov word ptr [ecx + 0x82], ax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov word ptr [ecx + 0x7c], ax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov word ptr [ecx + 0x7e], ax
  _asm cmp dword ptr [ebp - 4], 0x384
  _asm jge L0045d3b9
  _asm mov ecx, 0x384
  _asm mov eax, 0x384
  _asm sub eax, dword ptr [ebp - 4]
  _asm cdq
  _asm and edx, 3
  _asm add eax, edx
  _asm sar eax, 2
  _asm sub ecx, eax
  _asm mov dword ptr [ebp - 4], ecx
L0045d3b9:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm mov word ptr [ecx + 0x80], ax
  _asm jmp L0045c132
L0045d3ce:
  _asm jmp L0045c110
L0045d3d3:
  _asm cmp dword ptr DAT_00638ba8, 0
  _asm je L0045d3e5
  _asm call FUN_005235a0
L0045d3e5:
  ;
}
