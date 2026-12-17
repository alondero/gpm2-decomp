// MATCH: exact
// Oracle function at virtual address 0x0049de50. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638a32;
extern int DAT_00638ba8;
extern int DAT_00638cf0;
extern int DAT_00645d00;
extern int DAT_0064745c;
extern int DAT_0066d26a;
extern int DAT_0066d40a;
extern int DAT_0066dc37;
extern int DAT_0066e508;
extern int DAT_0067db2c;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00407d40();
int FUN_004087b0();
int FUN_00427b70();
int FUN_00482840();
int FUN_0049fa30();
int FUN_004a0a20();
int FUN_004a1f20();
int FUN_004aba40();
int FUN_004f5890();
int FUN_004f58c0();
int FUN_004f5fd0();
int FUN_004f86d0();
int FUN_004f8830();
int FUN_00506c40();
int FUN_005209f0();
int FUN_00522490();
int FUN_005226a0();
int FUN_00522750();
int abs();
int sprintf();
int strcpy();

int FUN_0049de50()
{
  unsigned char local_pad[1224];

  _asm lea eax, [ebp - 0x204]
  _asm mov dword ptr [ebp - 0x220], eax
  _asm lea eax, [ebp - 0x2fc]
  _asm mov dword ptr [ebp - 0x168], eax
  _asm mov dword ptr [ebp - 0x470], 0
  _asm mov dword ptr [ebp - 0x164], 0
  _asm mov dword ptr [ebp - 0x21c], 0
  _asm mov dword ptr [ebp - 0x464], 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L0049df4a
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm mov dword ptr [ebp - 0x470], 0
  _asm jmp L0049decb
L0049dec5:
  _asm inc dword ptr [ebp - 0x470]
L0049decb:
  _asm cmp dword ptr [ebp - 0x470], 3
  _asm jge L0049df39
  _asm movsx eax, word ptr DAT_00638cf0
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr [ebp - 0x470]
  _asm mov dword ptr [ebp - 0x22c], eax
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L0049df34
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm inc dword ptr [ebp - 0x46c]
L0049df34:
  _asm jmp L0049dec5
L0049df39:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp - 0x228], eax
  _asm jmp L0049e65e
L0049df4a:
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm jmp L0049df5f
L0049df59:
  _asm inc dword ptr [ebp - 0x46c]
L0049df5f:
  _asm cmp dword ptr [ebp - 0x46c], 0x27
  _asm jge L0049e23c
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0xc]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x14], ax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm dec eax
  _asm push eax
  _asm call FUN_004a0a20
  _asm add esp, 4
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov byte ptr [ebp + ecx - 0x460], al
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm inc eax
  _asm push eax
  _asm call FUN_004a0a20
  _asm add esp, 4
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov byte ptr [ebp + ecx - 0x258], al
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0x438], eax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L0049e07b
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L0049e08a
L0049e07b:
  _asm mov dword ptr [ebp - 0x498], 1
  _asm jmp L0049e094
L0049e08a:
  _asm mov dword ptr [ebp - 0x498], 0
L0049e094:
  _asm cmp dword ptr [ebp - 0x498], 0
  _asm jne L0049e0c8
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + eax*4 - 0x39c], 0xfffffffd
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + eax*4 - 0x140], 0xfffffffd
  _asm jmp L0049e237
L0049e0c8:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jg L0049e12a
  _asm mov eax, 0x32
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x502]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0x39c], eax
  _asm jmp L0049e185
L0049e12a:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xe]
  _asm add eax, ecx
  _asm add eax, 0x64
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0x39c], eax
L0049e185:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm je L0049e1d5
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x86
  _asm jne L0049e209
L0049e1d5:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm dec eax
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0x140], eax
  _asm jmp L0049e237
L0049e209:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0x140], eax
L0049e237:
  _asm jmp L0049df59
L0049e23c:
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm jmp L0049e251
L0049e24b:
  _asm inc dword ptr [ebp - 0x46c]
L0049e251:
  _asm cmp dword ptr [ebp - 0x46c], 0x26
  _asm jge L0049e474
  _asm mov dword ptr [ebp - 0x474], 0
  _asm jmp L0049e273
L0049e26d:
  _asm inc dword ptr [ebp - 0x474]
L0049e273:
  _asm cmp dword ptr [ebp - 0x474], 0x26
  _asm jge L0049e46f
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x140]
  _asm cmp dword ptr [ebp + eax*4 - 0x13c], ecx
  _asm jle L0049e365
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x398]
  _asm mov dword ptr [ebp - 0x468], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x39c]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x398], eax
  _asm mov eax, dword ptr [ebp - 0x468]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x39c], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x13c]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x140]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x13c], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x140], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x434]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x434], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x438], eax
  _asm jmp L0049e26d
L0049e365:
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x140]
  _asm cmp dword ptr [ebp + eax*4 - 0x13c], ecx
  _asm jne L0049e46a
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x39c]
  _asm cmp dword ptr [ebp + eax*4 - 0x398], ecx
  _asm jl L0049e46a
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x398]
  _asm mov dword ptr [ebp - 0x468], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x39c]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x398], eax
  _asm mov eax, dword ptr [ebp - 0x468]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x39c], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x13c]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x140]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x13c], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x140], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x434]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x434], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x438], eax
  _asm jmp L0049e26d
L0049e46a:
  _asm jmp L0049e26d
L0049e46f:
  _asm jmp L0049e24b
L0049e474:
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm jmp L0049e489
L0049e483:
  _asm inc dword ptr [ebp - 0x46c]
L0049e489:
  _asm cmp dword ptr [ebp - 0x46c], 0x1a
  _asm jge L0049e4fa
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x438]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov word ptr [ecx*2 + 0x66d200], ax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm jmp L0049e483
L0049e4fa:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0049e65e
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L0049e65e
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm je L0049e65e
  _asm lea eax, [ebp - 0x493]
  _asm mov dword ptr [ebp - 0x478], eax
  _asm mov byte ptr [ebp - 0x494], 0
  _asm mov dword ptr [ebp - 0x46c], 3
  _asm jmp L0049e54b
L0049e545:
  _asm inc dword ptr [ebp - 0x46c]
L0049e54b:
  _asm cmp dword ptr [ebp - 0x46c], 0x1a
  _asm jge L0049e625
  _asm mov eax, dword ptr [ebp - 0x46c]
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
  _asm jne L0049e620
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x14]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm cmp eax, ecx
  _asm je L0049e620
  _asm mov al, byte ptr [ebp - 0x46c]
  _asm mov ecx, dword ptr [ebp - 0x478]
  _asm mov byte ptr [ecx], al
  _asm inc dword ptr [ebp - 0x478]
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0xc]
  _asm mov ecx, dword ptr [ebp - 0x478]
  _asm mov byte ptr [ecx], al
  _asm inc dword ptr [ebp - 0x478]
  _asm inc byte ptr [ebp - 0x494]
L0049e620:
  _asm jmp L0049e545
L0049e625:
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x494]
  _asm test eax, eax
  _asm je L0049e65e
  _asm mov eax, dword ptr [ebp - 0x478]
  _asm lea ecx, [ebp - 0x494]
  _asm sub eax, ecx
  _asm push eax
  _asm lea eax, [ebp - 0x494]
  _asm push eax
  _asm push 0
  _asm push 0xfe
  _asm push 0
  _asm push 0x5b
  _asm call FUN_00506c40
  _asm add esp, 0x18
L0049e65e:
  _asm push 1
  _asm push 0x40
  _asm call FUN_00482840
  _asm add esp, 8
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049ea15
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm jmp L0049e68f
L0049e689:
  _asm inc dword ptr [ebp - 0x46c]
L0049e68f:
  _asm cmp dword ptr [ebp - 0x46c], 0x27
  _asm jge L0049ea15
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L0049ea10
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x14]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm cmp eax, ecx
  _asm jle L0049e833
  _asm movsx eax, byte ptr DAT_00638a32
  _asm test eax, eax
  _asm jle L0049e833
  _asm movsx eax, word ptr DAT_0064745c
  _asm cmp eax, -1
  _asm jne L0049e833
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm je L0049e829
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x71
  _asm je L0049e7c6
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x72
  _asm je L0049e7c6
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x3e8
  _asm jne L0049e829
L0049e7c6:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm inc eax
  _asm push eax
  _asm call FUN_004a0a20
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x300], eax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov al, byte ptr [ebp + eax - 0x258]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x300]
  _asm je L0049e829
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x300]
  _asm push eax
  _asm call FUN_005209f0
  _asm add esp, 0xc
L0049e829:
  _asm jmp L0049ea15
  _asm jmp L0049ea10
L0049e833:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x14]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0xc]
  _asm cmp eax, ecx
  _asm jge L0049ea10
  _asm movsx eax, byte ptr DAT_00638a32
  _asm test eax, eax
  _asm jle L0049ea10
  _asm movsx eax, word ptr DAT_0064745c
  _asm cmp eax, -1
  _asm jne L0049ea10
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm je L0049ea0b
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L0049ea0b
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm je L0049ea0b
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x86
  _asm je L0049ea0b
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm dec eax
  _asm push eax
  _asm call FUN_004a0a20
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x300], eax
  _asm mov eax, dword ptr [ebp - 0x300]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x71
  _asm je L0049e9d5
  _asm mov eax, dword ptr [ebp - 0x300]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x72
  _asm je L0049e9d5
  _asm mov eax, dword ptr [ebp - 0x300]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6c]
  _asm cmp eax, 0x3e8
  _asm jne L0049ea0b
L0049e9d5:
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov al, byte ptr [ebp + eax - 0x460]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x300]
  _asm je L0049ea0b
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x300]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm push eax
  _asm call FUN_005209f0
  _asm add esp, 0xc
L0049ea0b:
  _asm jmp L0049ea15
L0049ea10:
  _asm jmp L0049e689
L0049ea15:
  _asm push 5
  _asm call FUN_004f5890
  _asm add esp, 4
  _asm test eax, eax
  _asm je L0049ea36
  _asm movsx eax, word ptr DAT_0066d26a
  _asm test eax, eax
  _asm jne L0049ea3b
L0049ea36:
  _asm jmp L0049fa22
L0049ea3b:
  _asm push 5
  _asm call FUN_004f58c0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004f86d0
  _asm add esp, 4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049ea63
  _asm jmp L0049ea6d
L0049ea63:
  _asm call FUN_004f8830
  _asm jmp L0049fa22
L0049ea6d:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test ah, 2
  _asm je L0049ea83
  _asm jmp L0049ea92
L0049ea83:
  _asm call FUN_0049fa30
  _asm call FUN_004f8830
  _asm jmp L0049fa22
L0049ea92:
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm movsx eax, word ptr DAT_00638cf0
  _asm push eax
  _asm movsx eax, word ptr DAT_0067db2c
  _asm push eax
  _asm call FUN_004a1f20
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x218], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm cmp eax, dword ptr [ebp - 0x218]
  _asm je L0049ead6
  _asm mov eax, dword ptr [ebp - 0x218]
  _asm mov word ptr DAT_00645d00, ax
L0049ead6:
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm jmp L0049eaeb
L0049eae5:
  _asm inc dword ptr [ebp - 0x46c]
L0049eaeb:
  _asm cmp dword ptr [ebp - 0x46c], 0x27
  _asm jge L0049ec94
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov dword ptr [ebp - 0xa4], eax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp - 0xa4], eax
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0x438], eax
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L0049eb84
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L0049eb93
L0049eb84:
  _asm mov dword ptr [ebp - 0x49c], 1
  _asm jmp L0049eb9d
L0049eb93:
  _asm mov dword ptr [ebp - 0x49c], 0
L0049eb9d:
  _asm cmp dword ptr [ebp - 0x49c], 0
  _asm jne L0049ebd1
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + eax*4 - 0x39c], 0xfffffffd
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + eax*4 - 0x140], 0xfffffffd
  _asm jmp L0049ec8f
L0049ebd1:
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx ecx, word ptr [eax*2 + 0x65125a]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ebp - 0xa4]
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
  _asm mov eax, dword ptr [ebp - 0xa4]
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
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm mov ebx, 0x64
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + eax*4 - 0x39c], ecx
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651254]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0x140], eax
L0049ec8f:
  _asm jmp L0049eae5
L0049ec94:
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm jmp L0049eca9
L0049eca3:
  _asm inc dword ptr [ebp - 0x46c]
L0049eca9:
  _asm cmp dword ptr [ebp - 0x46c], 0x26
  _asm jge L0049eecc
  _asm mov dword ptr [ebp - 0x474], 0
  _asm jmp L0049eccb
L0049ecc5:
  _asm inc dword ptr [ebp - 0x474]
L0049eccb:
  _asm cmp dword ptr [ebp - 0x474], 0x26
  _asm jge L0049eec7
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x140]
  _asm cmp dword ptr [ebp + eax*4 - 0x13c], ecx
  _asm jle L0049edbd
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x398]
  _asm mov dword ptr [ebp - 0x468], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x39c]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x398], eax
  _asm mov eax, dword ptr [ebp - 0x468]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x39c], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x13c]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x140]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x13c], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x140], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x434]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x434], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x438], eax
  _asm jmp L0049ecc5
L0049edbd:
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x140]
  _asm cmp dword ptr [ebp + eax*4 - 0x13c], ecx
  _asm jne L0049eec2
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x39c]
  _asm cmp dword ptr [ebp + eax*4 - 0x398], ecx
  _asm jge L0049eec2
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x398]
  _asm mov dword ptr [ebp - 0x468], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x39c]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x398], eax
  _asm mov eax, dword ptr [ebp - 0x468]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x39c], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x13c]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x140]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x13c], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x140], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x434]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x474]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x434], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x474]
  _asm mov dword ptr [ebp + ecx*4 - 0x438], eax
  _asm jmp L0049ecc5
L0049eec2:
  _asm jmp L0049ecc5
L0049eec7:
  _asm jmp L0049eca3
L0049eecc:
  _asm mov dword ptr [ebp - 0x46c], 0
  _asm jmp L0049eee1
L0049eedb:
  _asm inc dword ptr [ebp - 0x46c]
L0049eee1:
  _asm cmp dword ptr [ebp - 0x46c], 0x27
  _asm jge L0049ef0d
  _asm mov eax, dword ptr [ebp - 0x46c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x46c]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm jmp L0049eedb
L0049ef0d:
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov dword ptr [ebp - 0x25c], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, 6
  _asm jl L0049ef67
  _asm movsx eax, word ptr DAT_00638cf0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6515fa]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0049ef76
L0049ef67:
  _asm mov dword ptr [ebp - 0x218], 0
  _asm jmp L0049efd3
L0049ef76:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, 0x14
  _asm jle L0049efac
  _asm mov dword ptr [ebp - 0x218], 0x14
  _asm jmp L0049efd3
L0049efac:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm sub eax, 3
  _asm mov dword ptr [ebp - 0x218], eax
L0049efd3:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L0049efed
  _asm mov dword ptr [ebp - 0x218], 0
L0049efed:
  _asm mov eax, dword ptr [ebp - 0x218]
  _asm mov dword ptr [ebp - 0x21c], eax
  _asm mov eax, dword ptr [ebp - 0x218]
  _asm mov dword ptr [ebp - 0x470], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049f024
  _asm mov dword ptr [ebp - 0x4a0], 6
  _asm jmp L0049f030
L0049f024:
  _asm mov eax, dword ptr [ebp - 0x228]
  _asm mov dword ptr [ebp - 0x4a0], eax
L0049f030:
  _asm mov eax, dword ptr [ebp - 0x470]
  _asm add eax, dword ptr [ebp - 0x4a0]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov dword ptr [ebp - 0x260], 0x20
  _asm jmp L0049f054
L0049f04e:
  _asm inc dword ptr [ebp - 0x470]
L0049f054:
  _asm mov eax, dword ptr [ebp - 0x470]
  _asm cmp dword ptr [ebp - 4], eax
  _asm jle L0049f72a
  _asm add dword ptr [ebp - 0x260], 0xf
  _asm mov eax, dword ptr [ebp - 0x21c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov dword ptr [ebp - 0x22c], eax
  _asm push 0xb
  _asm push 0xf
  _asm push 0x104
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0x1e
  _asm call FUN_00427b70
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0xc]
  _asm mov ecx, dword ptr [ebp - 0x22c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x10], ax
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov dword ptr [ebp - 0x214], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0x2e
  _asm mov eax, dword ptr [ebp - 0x214]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x71896c
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm mov ebx, 0x120
  _asm push 0
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0x9f
  _asm mov eax, dword ptr [ebp - 0x22c]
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
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm jne L0049f287
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c00
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4a4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0x21
  _asm mov eax, dword ptr [ebp - 0x4a4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2672
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4a8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0xd7
  _asm mov eax, dword ptr [ebp - 0x4a8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0049f71f
L0049f287:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0x21
  _asm mov eax, dword ptr [ebp - 0x470]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm test eax, eax
  _asm jge L0049f31d
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jle L0049f31d
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a0]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L0049f35f
L0049f31d:
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8d
  _asm je L0049f35f
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm push eax
  _asm call FUN_004aba40
  _asm add esp, 4
  _asm movsx eax, al
  _asm test eax, eax
  _asm je L0049f39f
L0049f35f:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2671
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4ac], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x4ac]
  _asm push eax
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L0049f6f5
L0049f39f:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049f43e
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, 1
  _asm jg L0049f43e
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x57c]
  _asm cmp eax, -1
  _asm jne L0049f43e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2672
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4b0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x4b0]
  _asm push eax
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L0049f6f5
L0049f43e:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049f476
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L0049f5a6
L0049f476:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049f52a
  _asm mov eax, dword ptr [ebp - 0x21c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ee]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm push eax
  _asm push 0x718970
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm jmp L0049f5a1
L0049f52a:
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e4]
  _asm push eax
  _asm push 0x718984
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L0049f5a1:
  _asm jmp L0049f6f5
L0049f5a6:
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm push eax
  _asm lea eax, [ebp - 0x4bc]
  _asm push eax
  _asm call FUN_00522750
  _asm add esp, 0xc
  _asm lea ecx, [ebp - 0x210]
  _asm mov edx, dword ptr [eax]
  _asm mov dword ptr [ecx], edx
  _asm mov edx, dword ptr [eax + 4]
  _asm mov dword ptr [ecx + 4], edx
  _asm mov eax, dword ptr [eax + 8]
  _asm mov dword ptr [ecx + 8], eax
  _asm movsx eax, word ptr [ebp - 0x210]
  _asm test eax, eax
  _asm jne L0049f6ba
  _asm cmp dword ptr [ebp - 0x470], 0
  _asm jne L0049f601
  _asm mov byte ptr [ebp - 0x160], 0
  _asm jmp L0049f6b5
L0049f601:
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x205]
  _asm test eax, eax
  _asm je L0049f643
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm cmp dword ptr [ebp - 0x25c], eax
  _asm je L0049f643
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0xd2
  _asm push 0x718994
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0049f66e
L0049f643:
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x205]
  _asm test eax, eax
  _asm jne L0049f66e
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0xd2
  _asm push 0x718998
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0049f66e:
  _asm movsx eax, word ptr [ebp - 0x208]
  _asm push eax
  _asm call abs
  _asm add esp, 4
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x20a]
  _asm push eax
  _asm call abs
  _asm add esp, 4
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x20c]
  _asm push eax
  _asm call abs
  _asm add esp, 4
  _asm push eax
  _asm push 0x71899c
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L0049f6b5:
  _asm jmp L0049f6f5
L0049f6ba:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2672
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4c0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x4c0]
  _asm push eax
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L0049f6f5:
  _asm cmp dword ptr [ebp - 0x470], 0
  _asm je L0049f71f
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm push 0xd8
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0049f71f:
  _asm inc dword ptr [ebp - 0x21c]
  _asm jmp L0049f04e
L0049f72a:
  _asm cmp dword ptr [ebp - 0x218], 0
  _asm jne L0049fa18
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0049fa18
  _asm movsx eax, word ptr DAT_0066d26a
  _asm test eax, eax
  _asm je L0049fa18
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm push eax
  _asm call FUN_004aba40
  _asm add esp, 4
  _asm movsx eax, al
  _asm test eax, eax
  _asm jne L0049f813
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm test eax, eax
  _asm jg L0049f7eb
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jle L0049f7eb
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5a0]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L0049f813
L0049f7eb:
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8d
  _asm jne L0049f853
L0049f813:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2671
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4c4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x4c4]
  _asm push eax
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L0049fa00
L0049f853:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L0049f900
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4e2]
  _asm push eax
  _asm push 0x7189ac
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm jmp L0049fa00
L0049f900:
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm push eax
  _asm call FUN_00522490
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x470], eax
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm cmp eax, 1
  _asm jg L0049f9a4
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x57c]
  _asm cmp eax, -1
  _asm jne L0049f9a4
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2672
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4c8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x4c8]
  _asm push eax
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L0049fa00
L0049f9a4:
  _asm mov eax, dword ptr [ebp - 0x470]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm push eax
  _asm call FUN_005226a0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x224], eax
  _asm mov eax, dword ptr [ebp - 0x224]
  _asm movsx eax, word ptr [eax + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x224]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x224]
  _asm movsx eax, word ptr [eax + 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x224]
  _asm movsx eax, word ptr [eax + 2]
  _asm push eax
  _asm push 0x7189c0
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
L0049fa00:
  _asm push 0
  _asm push 0x2f
  _asm push 0xd8
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0049fa18:
  _asm call FUN_004f5fd0
  _asm call FUN_004f8830
L0049fa22:
  ;
}
