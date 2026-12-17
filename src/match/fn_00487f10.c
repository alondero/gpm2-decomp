// MATCH: exact
// Oracle function at virtual address 0x00487f10. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern int DAT_00651240;
extern int DAT_00661137;
extern int DAT_0066d188;
extern int DAT_0066d252;
extern int DAT_0066d26a;
extern int DAT_0066dc37;
int FUN_004870a0();
int FUN_00514530();
int FUN_0051f690();
int FUN_00520720();
int rand();

int FUN_00487f10()
{
  unsigned char local_pad[24];

  _asm mov dword ptr [ebp - 0x18], 0
  _asm mov dword ptr [ebp - 0xc], 0
  _asm mov dword ptr [ebp - 0x10], 0
  _asm mov dword ptr [ebp - 0x18], 0
  _asm jmp L00487f3d
L00487f3a:
  _asm inc dword ptr [ebp - 0x18]
L00487f3d:
  _asm cmp dword ptr [ebp - 0x18], 0xd
  _asm jge L00487f63
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6515fa], 0
  _asm jmp L00487f3a
L00487f63:
  _asm mov al, byte ptr DAT_0066d188
  _asm and eax, 0xffff00ff
  _asm mov word ptr DAT_0066d252, ax
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L00487f82
L00487f7f:
  _asm inc dword ptr [ebp - 4]
L00487f82:
  _asm cmp dword ptr [ebp - 4], 0x1a
  _asm jge L004888f2
  _asm mov dword ptr [ebp - 0x18], 0
  _asm jmp L00487f9b
L00487f98:
  _asm inc dword ptr [ebp - 0x18]
L00487f9b:
  _asm cmp dword ptr [ebp - 0x18], 0x27
  _asm jge L00487fff
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x502]
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jne L00487ffa
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L00487ffa
  _asm jmp L00487fff
L00487ffa:
  _asm jmp L00487f98
L00487fff:
  _asm cmp dword ptr [ebp - 0x18], 0x27
  _asm jge L004888ed
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L0048805d
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L0048805d
L0048805d:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x6515fa]
  _asm inc dword ptr [ebp - 0x10]
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x68], 0
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ax, word ptr [eax*2 + 0x638bb0]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 4], ax
  _asm inc dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ax, word ptr [eax*2 + 0x638bb0]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx], ax
  _asm inc dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ax, word ptr [eax*2 + 0x638bb0]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 2], ax
  _asm inc dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm movsx eax, word ptr [eax*2 + 0x638bb0]
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xa], ax
  _asm inc dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ax, word ptr [eax*2 + 0x638bb0]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x66], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x66]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x62], ax
  _asm inc dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x28], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1a], 0
  _asm mov ax, word ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x1c], ax
  _asm mov ax, word ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x1e], ax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4e8], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4e8]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4e6], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4e6]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4e4], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4e4]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4e2], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f0], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f0]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ee], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ee]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ec], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4ec]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4ea], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f8], 0x270f
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f8]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4f6], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f6]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4f4], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f4]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4f2], ax
  _asm mov eax, dword ptr [ebp - 0x18]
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
  _asm je L00488573
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x7e], 0x14
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x510], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x511], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x80], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x512], 0
L00488573:
  _asm movsx eax, byte ptr DAT_00661137
  _asm test eax, eax
  _asm jne L00488637
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 0xa
  _asm jge L004885bf
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x7e], 0x14
L004885bf:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x510], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x511], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x80], 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x512], 0
L00488637:
  _asm mov eax, dword ptr [ebp - 0x18]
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
  _asm je L0048868c
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_004870a0
  _asm add esp, 4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066d188
  _asm mov dword ptr [ebp - 0x14], eax
L0048868c:
  _asm movsx eax, byte ptr DAT_00661137
  _asm test eax, eax
  _asm je L004886ab
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00651240
  _asm cmp eax, 1
  _asm jne L004888ed
L004886ab:
  _asm mov dword ptr [ebp - 8], 0
  _asm jmp L004886ba
L004886b7:
  _asm inc dword ptr [ebp - 8]
L004886ba:
  _asm cmp dword ptr [ebp - 8], 4
  _asm jge L004886e8
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x5e], 0xff
  _asm jmp L004886b7
L004886e8:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066d188
  _asm mov dword ptr [ebp - 0x14], eax
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004887b7
  _asm cmp dword ptr [ebp - 0x14], 0x32
  _asm jle L004887b7
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm cdq
  _asm and edx, 3
  _asm add eax, edx
  _asm sar eax, 2
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov ebx, dword ptr [ebp - 0x14]
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm sub ebx, eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x5e], bl
  _asm mov ebx, dword ptr [ebp - 0x14]
  _asm add ebx, ebx
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm sub ebx, eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x5f], bl
  _asm mov ebx, dword ptr [ebp - 0x14]
  _asm lea ebx, [ebx + ebx*2]
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm sub ebx, eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x60], bl
  _asm jmp L00488811
L004887b7:
  _asm mov ecx, 3
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov al, byte ptr [ebp - 0x14]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x5e], al
  _asm mov ebx, dword ptr [ebp - 0x14]
  _asm add ebx, ebx
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm sub ebx, eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x5f], bl
L00488811:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004888c8
  _asm mov dword ptr [ebp - 0x14], 0
  _asm jmp L00488847
L00488844:
  _asm inc dword ptr [ebp - 0x14]
L00488847:
  _asm cmp dword ptr [ebp - 0x14], 4
  _asm jge L004888c8
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5e]
  _asm and eax, 0xff
  _asm cmp eax, 0xff
  _asm je L004888c3
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5e]
  _asm and eax, 0xff
  _asm sub eax, 3
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm mov edx, dword ptr [ebp - 0x18]
  _asm mov ebx, edx
  _asm shl edx, 9
  _asm add edx, ebx
  _asm add edx, ebx
  _asm lea edx, [edx + edx*2]
  _asm add ecx, edx
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x5e], al
L004888c3:
  _asm jmp L00488844
L004888c8:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_00514530
  _asm add esp, 4
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x7e], al
L004888ed:
  _asm jmp L00487f7f
L004888f2:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004888ff
L004888ff:
  _asm mov word ptr DAT_0066d26a, 0x27
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L00488922
  _asm call FUN_0051f690
  _asm call FUN_00520720
L00488922:
  _asm mov byte ptr DAT_00661137, 1
L00488929:
  ;
}
