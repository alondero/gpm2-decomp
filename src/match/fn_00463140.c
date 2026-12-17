// MATCH: exact
// Oracle function at virtual address 0x00463140. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00681188;
extern int DAT_00681194;
extern int DAT_006909da;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern int DAT_006be744;
extern int DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_00715088;
extern int DAT_007208a0;
int FUN_00406de0();
int FUN_004097f0();
int FUN_0044ad40();
int FUN_0045b510();
int FUN_0045b630();
int FUN_00476d50();
int FUN_004a63f0();
int FUN_004c9950();
int sprintf();

int FUN_00463140()
{
  unsigned char local_pad[216];

  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00681188
  _asm mov dword ptr [ebp - 0xac], eax
  _asm mov dword ptr [ebp - 0xa0], 0
  _asm mov dword ptr [ebp - 0x94], 0x14
  _asm mov dword ptr [ebp - 0x9c], 0x56
  _asm mov dword ptr [ebp - 4], 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00681188
  _asm mov dword ptr [ebp - 0xac], eax
  _asm jmp L00463196
L00463190:
  _asm inc dword ptr [ebp - 0xac]
L00463196:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00681194
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00681188
  _asm add eax, ecx
  _asm cmp eax, dword ptr [ebp - 0xac]
  _asm jle L0046321a
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00681188
  _asm cmp eax, 0x13
  _asm jne L004631fd
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00681188
  _asm sub eax, ecx
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov al, byte ptr [eax + ecx*4 + 0x69f050]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L00463215
L004631fd:
  _asm push 1
  _asm mov eax, dword ptr DAT_00715088
  _asm dec eax
  _asm push eax
  _asm push 2
  _asm call FUN_0044ad40
  _asm add esp, 0xc
  _asm jmp L0046321a
L00463215:
  _asm jmp L00463190
L0046321a:
  _asm cmp dword ptr DAT_0069c99c, -1
  _asm je L00463611
  _asm cmp dword ptr DAT_0069c99c, 0x13
  _asm jl L004632d0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f3e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov ebx, 0xa
  _asm mov al, byte ptr [eax + ecx*4 + 0x69f03d]
  _asm and eax, 0xff
  _asm cdq
  _asm idiv ebx
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0x64
  _asm push 0
  _asm push 0xe6
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm jmp L00463611
L004632d0:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f36
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0x64
  _asm push 0
  _asm push 0xe6
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xa0], eax
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm push eax
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr DAT_006be744
  _asm add eax, 0xe8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm add eax, dword ptr DAT_006e8eec
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00681188
  _asm sub eax, ecx
  _asm add eax, eax
  _asm inc eax
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b510
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xb0], eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov cl, byte ptr [ecx + 0x715f80]
  _asm and ecx, 0xff
  _asm dec ecx
  _asm cmp eax, ecx
  _asm jne L00463414
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm dec eax
  _asm mov dword ptr [ebp - 0xa0], eax
L00463414:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x222a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xbc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm lea eax, [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b630
  _asm add esp, 0x14
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0xdc
  _asm push 0
  _asm push 0xf6
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xa0], eax
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm push eax
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr DAT_006be744
  _asm add eax, 0xe6
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm add eax, dword ptr DAT_006e8eec
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00681188
  _asm sub eax, ecx
  _asm add eax, eax
  _asm inc eax
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0045b510
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xb0], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm mov cl, byte ptr [ecx + 0x715f80]
  _asm and ecx, 0xff
  _asm dec ecx
  _asm cmp eax, ecx
  _asm jne L00463584
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm dec eax
  _asm mov dword ptr [ebp - 0xa0], eax
L00463584:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x222b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm lea eax, [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b630
  _asm add esp, 0x14
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0xdc
  _asm push 0
  _asm push 0x106
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
L00463611:
  _asm mov dword ptr [ebp - 0xa0], 0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x222c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc4], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0x22
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006909da
  _asm cmp eax, 1
  _asm jne L00463719
  _asm cmp dword ptr DAT_0069c99c, 0x13
  _asm jge L004636c9
  _asm mov dword ptr [ebp - 0x9c], 0xc8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x222d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc8], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0x22
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm jmp L00463714
L004636c9:
  _asm mov dword ptr [ebp - 0x9c], 0xc8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x222d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xcc], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0x22
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
L00463714:
  _asm jmp L00463764
L00463719:
  _asm mov dword ptr [ebp - 0x9c], 0xc8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x222e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd0], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0x22
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
L00463764:
  _asm mov dword ptr [ebp - 4], 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00681188
  _asm mov dword ptr [ebp - 0xac], eax
  _asm jmp L00463783
L0046377d:
  _asm inc dword ptr [ebp - 0xac]
L00463783:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00681194
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00681188
  _asm add eax, ecx
  _asm cmp eax, dword ptr [ebp - 0xac]
  _asm jle L00463a29
  _asm mov eax, dword ptr DAT_0069c99c
  _asm cmp dword ptr [ebp - 0xac], eax
  _asm jne L004637c0
  _asm mov dword ptr [ebp - 0x98], 0xdc
  _asm jmp L004637ca
L004637c0:
  _asm mov dword ptr [ebp - 0x98], 0xb
L004637ca:
  _asm cmp dword ptr DAT_00695f00, 0x459110
  _asm jne L00463804
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00681188
  _asm sub eax, ecx
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00476d50
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm jmp L00463876
L00463804:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006909da
  _asm cmp eax, 1
  _asm jne L00463846
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xac]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2 - 3]
  _asm mov eax, dword ptr [eax*2 + 0x6b2250]
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm jmp L00463876
L00463846:
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xac]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2 - 3]
  _asm mov eax, dword ptr [eax*2 + 0x6b2250]
  _asm sar eax, 3
  _asm mov dword ptr [ebp - 0xa8], eax
L00463876:
  _asm cmp dword ptr [ebp - 0xac], 0xf
  _asm jne L004638b3
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xac]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2 - 6]
  _asm mov eax, dword ptr [eax*2 + 0x6b2250]
  _asm sar eax, 3
  _asm mov dword ptr [ebp - 0xa8], eax
L004638b3:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00681188
  _asm cmp eax, 0x13
  _asm jne L004638fd
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00681188
  _asm sub eax, ecx
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov al, byte ptr [eax + ecx*4 + 0x69f050]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L00463a24
L004638fd:
  _asm cmp dword ptr [ebp - 0xac], 0x12
  _asm je L00463a24
  _asm cmp dword ptr [ebp - 0xac], 0x10
  _asm je L00463a24
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm add eax, eax
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x32
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm inc dword ptr [ebp - 4]
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006909da
  _asm cmp eax, 1
  _asm jne L004639e2
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f37
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm push 0x717ad0
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm add eax, eax
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x32
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm jmp L00463a1e
L004639e2:
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm add eax, eax
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x32
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm push 0x717ad4
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
L00463a1e:
  _asm inc dword ptr [ebp - 0xa0]
L00463a24:
  _asm jmp L0046377d
L00463a29:
  _asm cmp dword ptr [ebp - 4], 0
  _asm jne L00463a77
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x240d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd8], 0x6dace0
  _asm push 0xdc
  _asm push 0
  _asm push 0x40
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
L00463a77:
  ;
}
