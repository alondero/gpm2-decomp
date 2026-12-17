// MATCH: exact
// Oracle function at virtual address 0x004a9420. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00645fca;
extern int DAT_0066dc37;
extern int DAT_00692fdc;
extern int DAT_006b1fac;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7350;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00407d40();
int FUN_004087b0();
int FUN_004091c0();
int FUN_004a9060();
int FUN_004a9d50();
int FUN_004aad90();
int FUN_004c32f0();
int FUN_0051ef20();
int rand();
int sprintf();
int strcpy();

int FUN_004a9420()
{
  unsigned char local_pad[576];

  _asm mov dword ptr [ebp - 0x20c], 0
  _asm lea eax, [ebp - 0x1dc]
  _asm mov dword ptr [ebp - 0x10c], eax
  _asm mov dword ptr [ebp - 4], 1
  _asm call FUN_004a9060
  _asm movsx eax, word ptr DAT_006b1fac
  _asm test eax, eax
  _asm je L004a947d
  _asm lea eax, [ebp - 0x228]
  _asm push eax
  _asm call FUN_004aad90
  _asm add esp, 4
  _asm lea edi, [ebp - 0x200]
  _asm mov esi, eax
  _asm mov ecx, 6
  _asm rep movsd
  _asm movsw
L004a947d:
  _asm mov dword ptr DAT_00692fdc, 0
  _asm call FUN_004a9d50
  _asm mov dword ptr [ebp - 0x20c], 0
  _asm jmp L004a94a1
L004a949b:
  _asm inc dword ptr [ebp - 0x20c]
L004a94a1:
  _asm cmp dword ptr [ebp - 0x20c], 0x1a
  _asm jge L004a94df
  _asm mov dword ptr [ebp - 0xc], 0
  _asm jmp L004a94bd
L004a94ba:
  _asm inc dword ptr [ebp - 0xc]
L004a94bd:
  _asm cmp dword ptr [ebp - 0xc], 0x27
  _asm jge L004a94da
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov dword ptr [eax*4 + 0x67db30], 0
  _asm jmp L004a94ba
L004a94da:
  _asm jmp L004a949b
L004a94df:
  _asm mov dword ptr [ebp - 8], 0
  _asm mov dword ptr [ebp - 0x20c], 0
  _asm jmp L004a94fb
L004a94f5:
  _asm inc dword ptr [ebp - 0x20c]
L004a94fb:
  _asm cmp dword ptr [ebp - 0x20c], 0x1a
  _asm jge L004a9c4f
  _asm cmp dword ptr [ebp - 8], 0xd
  _asm jl L004a9521
  _asm mov dword ptr [ebp - 0x204], 0x144
  _asm jmp L004a952b
L004a9521:
  _asm mov dword ptr [ebp - 0x204], 7
L004a952b:
  _asm cmp dword ptr [ebp - 8], 0xd
  _asm jl L004a9549
  _asm mov eax, dword ptr [ebp - 8]
  _asm sub eax, 0xd
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x22c], eax
  _asm jmp L004a9555
L004a9549:
  _asm mov eax, dword ptr [ebp - 8]
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x22c], eax
L004a9555:
  _asm mov eax, dword ptr [ebp - 0x22c]
  _asm add eax, 0x98
  _asm mov dword ptr [ebp - 0x208], eax
  _asm mov dword ptr [ebp - 0xc], 0
  _asm jmp L004a9575
L004a9572:
  _asm inc dword ptr [ebp - 0xc]
L004a9575:
  _asm cmp dword ptr [ebp - 0xc], 0x27
  _asm jge L004a964b
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x502]
  _asm cmp eax, dword ptr [ebp - 0x20c]
  _asm jne L004a9646
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm cmp dword ptr [eax*4 + 0x67db30], 0
  _asm jne L004a9646
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004a960d
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x16
  _asm jne L004a961c
L004a960d:
  _asm mov dword ptr [ebp - 0x230], 1
  _asm jmp L004a9626
L004a961c:
  _asm mov dword ptr [ebp - 0x230], 0
L004a9626:
  _asm cmp dword ptr [ebp - 0x230], 0
  _asm je L004a9646
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov dword ptr [eax*4 + 0x67db30], 1
  _asm jmp L004a964b
L004a9646:
  _asm jmp L004a9572
L004a964b:
  _asm cmp dword ptr [ebp - 0xc], 0x27
  _asm jl L004a96d5
  _asm mov dword ptr [ebp - 0xc], 0
  _asm jmp L004a9664
L004a9661:
  _asm inc dword ptr [ebp - 0xc]
L004a9664:
  _asm cmp dword ptr [ebp - 0xc], 0x27
  _asm jge L004a96d5
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm cmp dword ptr [eax*4 + 0x67db30], 0
  _asm jne L004a96d0
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm call FUN_0051ef20
  _asm add esp, 4
  _asm test eax, eax
  _asm je L004a96d0
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L004a96d0
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov dword ptr [eax*4 + 0x67db30], 1
  _asm jmp L004a96d5
L004a96d0:
  _asm jmp L004a9661
L004a96d5:
  _asm cmp dword ptr [ebp - 0xc], 0x27
  _asm jge L004a9c4a
  _asm cmp dword ptr [ebp - 8], 0xd
  _asm jl L004a96f8
  _asm mov dword ptr [ebp - 0x204], 0x144
  _asm jmp L004a9702
L004a96f8:
  _asm mov dword ptr [ebp - 0x204], 7
L004a9702:
  _asm cmp dword ptr [ebp - 8], 0xd
  _asm jl L004a9720
  _asm mov eax, dword ptr [ebp - 8]
  _asm sub eax, 0xd
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x234], eax
  _asm jmp L004a972c
L004a9720:
  _asm mov eax, dword ptr [ebp - 8]
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x234], eax
L004a972c:
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm add eax, 0x98
  _asm mov dword ptr [ebp - 0x208], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fc]
  _asm cmp eax, 0x270f
  _asm je L004a9819
  _asm movsx eax, word ptr [ebp - 0x1f4]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x1f6]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x1f8]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1cac]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1caa]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1ca8]
  _asm push eax
  _asm push 0
  _asm call FUN_004c32f0
  _asm add esp, 0x20
  _asm test eax, eax
  _asm je L004a9801
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov word ptr [eax + ecx + 0x6b1cb2], 2
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm jmp L004a9819
L004a9801:
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov word ptr [eax + ecx + 0x6b1cb2], 1
L004a9819:
  _asm movsx eax, byte ptr DAT_006dd4f8
  _asm cmp eax, 0xb
  _asm jne L004a987b
  _asm mov eax, dword ptr [ebp - 0xc]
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
  _asm jne L004a9874
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm jmp L004a987b
L004a9874:
  _asm mov byte ptr DAT_006dd4f8, 0xb
L004a987b:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fc]
  _asm cmp eax, 0x270f
  _asm je L004a98c4
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm inc eax
  _asm push eax
  _asm push 0x718c48
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004a98d8
L004a98c4:
  _asm push 0x718c50
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004a98d8:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm push eax
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm add eax, 0x16
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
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
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm add eax, 0x8a
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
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
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fc]
  _asm cmp eax, 0x270f
  _asm jne L004a9a40
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x504]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004a9a27
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c87
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x238], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm push eax
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm jmp L004a9a3b
L004a9a27:
  _asm push 0x718c54
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004a9a3b:
  _asm jmp L004a9ab3
L004a9a40:
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1cac]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1caa]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1ca8]
  _asm push eax
  _asm push 0x718c60
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm movsx eax, byte ptr DAT_006dd4f8
  _asm cmp eax, 0x64
  _asm jne L004a9ab3
  _asm mov dword ptr DAT_00692fdc, 1
L004a9ab3:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm add eax, 0xe0
  _asm push eax
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L004a9c3d
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fc]
  _asm cmp eax, 0x270f
  _asm je L004a9bf1
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x505]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jl L004a9b63
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x505]
  _asm and eax, 0xff
  _asm cmp eax, 0xb
  _asm jle L004a9b91
L004a9b63:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add eax, 3
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x505], al
L004a9b91:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x505]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x718c70
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x505]
  _asm mov ecx, dword ptr [ebp - 0x10c]
  _asm mov byte ptr [ecx + 2], al
  _asm jmp L004a9c05
L004a9bf1:
  _asm push 0x718c74
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L004a9c05:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0x204]
  _asm add ebx, 0x128
  _asm push 0
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004a9c3d:
  _asm inc dword ptr [ebp - 8]
  _asm add dword ptr [ebp - 0x10c], 8
  _asm inc dword ptr [ebp - 4]
L004a9c4a:
  _asm jmp L004a94f5
L004a9c4f:
  _asm movsx eax, word ptr DAT_006b1fac
  _asm test eax, eax
  _asm je L004a9cd0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2670
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x23c], 0x6dace0
  _asm movsx eax, word ptr [ebp - 0x1f4]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x1f6]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x1f8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm push eax
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0
  _asm push 0x178
  _asm push 8
  _asm lea eax, [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004a9cd0:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm mov eax, dword ptr DAT_006f7350
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm push 0x176
  _asm push 0x140
  _asm movsx eax, byte ptr DAT_00645fca
  _asm add eax, 0x4e
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0xff
  _asm push 0x6dace0
  _asm movsx eax, byte ptr DAT_00645fca
  _asm add eax, 0x267b
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x240], 0x6dace0
  _asm push 0
  _asm push 0x178
  _asm push 0x159
  _asm mov eax, dword ptr [ebp - 0x240]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004a9d46:
  ;
}
