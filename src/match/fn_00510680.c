// MATCH: exact
// Oracle function at virtual address 0x00510680. Assembly-lifted starter.

extern int DAT_00638ba8;
extern int DAT_00645dda;
extern int DAT_0064745c;
extern int DAT_0067dbd0;
int FUN_004a0930();
int FUN_00522da0();

int FUN_00510680()
{
  unsigned char local_pad[524];

  _asm mov dword ptr [ebp - 0x200], 0
  _asm mov dword ptr [ebp - 0xa4], 0
  _asm mov dword ptr [ebp - 0x158], 0
  _asm mov dword ptr [ebp - 0x200], 0
  _asm jmp L005106bf
L005106b9:
  _asm inc dword ptr [ebp - 0x200]
L005106bf:
  _asm cmp dword ptr [ebp - 0x200], 0x27
  _asm jge L0051084f
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov ecx, dword ptr [ebp - 0x200]
  _asm mov dword ptr [ebp + ecx*4 - 0x1f4], eax
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L00510739
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L00510748
L00510739:
  _asm mov dword ptr [ebp - 0x20c], 1
  _asm jmp L00510752
L00510748:
  _asm mov dword ptr [ebp - 0x20c], 0
L00510752:
  _asm cmp dword ptr [ebp - 0x20c], 0
  _asm jne L00510786
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov dword ptr [ebp + eax*4 - 0x154], 0xfffffffd
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov dword ptr [ebp + eax*4 - 0xa0], 0xfffffffd
  _asm jmp L0051084a
L00510786:
  _asm inc dword ptr [ebp - 0x158]
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx ecx, word ptr [eax*2 + 0x651258]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x65125a]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x200]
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
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm mov ebx, 0x64
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov dword ptr [ebp + eax*4 - 0x154], ecx
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651254]
  _asm mov ecx, dword ptr [ebp - 0x200]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
L0051084a:
  _asm jmp L005106b9
L0051084f:
  _asm mov dword ptr [ebp - 0x200], 0
  _asm jmp L00510864
L0051085e:
  _asm inc dword ptr [ebp - 0x200]
L00510864:
  _asm cmp dword ptr [ebp - 0x200], 0x26
  _asm jge L00510a87
  _asm mov dword ptr [ebp - 0x208], 0
  _asm jmp L00510886
L00510880:
  _asm inc dword ptr [ebp - 0x208]
L00510886:
  _asm cmp dword ptr [ebp - 0x208], 0x26
  _asm jge L00510a82
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0xa0]
  _asm cmp dword ptr [ebp + eax*4 - 0x9c], ecx
  _asm jle L00510978
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x150]
  _asm mov dword ptr [ebp - 0x1fc], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x154]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x150], eax
  _asm mov eax, dword ptr [ebp - 0x1fc]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x154], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x9c]
  _asm mov dword ptr [ebp - 0xb0], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x9c], eax
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1f0]
  _asm mov dword ptr [ebp - 0xb0], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x1f0], eax
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x1f4], eax
  _asm jmp L00510880
L00510978:
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0xa0]
  _asm cmp dword ptr [ebp + eax*4 - 0x9c], ecx
  _asm jne L00510a7d
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x154]
  _asm cmp dword ptr [ebp + eax*4 - 0x150], ecx
  _asm jge L00510a7d
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x150]
  _asm mov dword ptr [ebp - 0x1fc], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x154]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x150], eax
  _asm mov eax, dword ptr [ebp - 0x1fc]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x154], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x9c]
  _asm mov dword ptr [ebp - 0xb0], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x9c], eax
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1f0]
  _asm mov dword ptr [ebp - 0xb0], eax
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x1f0], eax
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm mov ecx, dword ptr [ebp - 0x208]
  _asm mov dword ptr [ebp + ecx*4 - 0x1f4], eax
  _asm jmp L00510880
L00510a7d:
  _asm jmp L00510880
L00510a82:
  _asm jmp L0051085e
L00510a87:
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx ecx, word ptr [eax*2 + 0x651258]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x65125a]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add ecx, eax
  _asm movsx eax, word ptr DAT_0064745c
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
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm mov ebx, 0x64
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm mov dword ptr [ebp - 0xa8], ecx
  _asm mov al, byte ptr [ebp - 0x158]
  _asm mov byte ptr DAT_00645dda, al
  _asm mov dword ptr [ebp - 0x204], 0
  _asm jmp L00510b40
L00510b3a:
  _asm inc dword ptr [ebp - 0x204]
L00510b40:
  _asm cmp dword ptr [ebp - 0x204], 0x27
  _asm jge L00510b71
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0xc], 0x1a
  _asm jmp L00510b3a
L00510b71:
  _asm mov dword ptr [ebp - 0x204], 0
  _asm jmp L00510b86
L00510b80:
  _asm inc dword ptr [ebp - 0x204]
L00510b86:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00645dda
  _asm cmp eax, dword ptr [ebp - 0x204]
  _asm jle L005111d2
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1f4]
  _asm mov dword ptr [ebp - 0xb8], eax
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651250], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651252], ax
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651254]
  _asm dec eax
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm movsx ecx, word ptr [ecx*2 + 0x651254]
  _asm cmp eax, ecx
  _asm jg L00511113
  _asm cmp dword ptr [ebp - 0x204], 0
  _asm je L00511113
  _asm movsx eax, word ptr DAT_0064745c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm call FUN_004a0930
  _asm add esp, 8
  _asm imul eax, dword ptr DAT_0067dbd0
  _asm mov dword ptr [ebp - 0xb4], eax
  _asm shr dword ptr [ebp - 0xb4], 1
  _asm mov ecx, 0x8ca0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x1f8], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 5
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
  _asm mov ecx, 0x258
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 4], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 0xb4], eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov dword ptr [ebp - 0xac], eax
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x65125c]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125c], ax
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x65125a]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125a], ax
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x651258]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651258], ax
  _asm movsx eax, word ptr DAT_0064745c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x651256]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651256], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm add eax, dword ptr [ebp - 0xac]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125c], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cmp eax, 0x3e8
  _asm jl L00510e4e
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm sub eax, 0x3e8
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125c], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm inc word ptr [eax*2 + 0x65125a]
L00510e4e:
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125a]
  _asm add eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125a], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125a]
  _asm cmp eax, 0x3c
  _asm jl L00510edb
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125a]
  _asm sub eax, 0x3c
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x65125a], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm inc word ptr [eax*2 + 0x651258]
L00510edb:
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651258]
  _asm add eax, dword ptr [ebp - 0x1f8]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651258], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651258]
  _asm cmp eax, 0x3c
  _asm jl L00510f6b
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651258]
  _asm sub eax, 0x3c
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651258], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm inc word ptr [eax*2 + 0x651256]
L00510f6b:
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x651256]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ea], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ea]
  _asm mov ecx, dword ptr [ebp - 0x204]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x66dc46], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x651258]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ec], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ec]
  _asm mov ecx, dword ptr [ebp - 0x204]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x66dc48], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x65125a]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ee], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ee]
  _asm mov ecx, dword ptr [ebp - 0x204]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x66dc4a], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x65125c]
  _asm mov ecx, dword ptr [ebp - 0xb8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4f0], ax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f0]
  _asm mov ecx, dword ptr [ebp - 0x204]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x66dc4c], ax
L00511113:
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ee]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm push 0x69cbb0
  _asm call FUN_00522da0
  _asm add esp, 0x1c
  _asm jmp L00510b80
L005111d2:
  ;
}
