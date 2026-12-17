// MATCH: exact
// Oracle function at virtual address 0x004877e0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_006b1fac;
int FUN_004c3230();

int FUN_004877e0()
{
  unsigned char local_pad[504];

  _asm mov dword ptr [ebp - 0x1e4], 0
  _asm mov dword ptr [ebp - 0x1d8], 0
  _asm mov dword ptr [ebp - 0x1ec], 0x27
  _asm mov dword ptr [ebp - 0x1f8], 0
  _asm jmp L0048781f
L00487819:
  _asm inc dword ptr [ebp - 0x1e4]
L0048781f:
  _asm cmp dword ptr [ebp - 0x1e4], 0x27
  _asm jge L00487853
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x502], 0x27
  _asm jmp L00487819
L00487853:
  _asm mov dword ptr [ebp - 0x1e4], 0
  _asm jmp L00487868
L00487862:
  _asm inc dword ptr [ebp - 0x1e4]
L00487868:
  _asm movsx eax, word ptr DAT_006b1fac
  _asm cmp eax, dword ptr [ebp - 0x1e4]
  _asm jle L00487964
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1ca0]
  _asm mov dword ptr [ebp - 0x1f0], eax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ax, word ptr [eax + ecx + 0x6b1ca8]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4fc], ax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ax, word ptr [eax + ecx + 0x6b1caa]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4fe], ax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ax, word ptr [eax + ecx + 0x6b1cac]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x500], ax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x502], ax
  _asm jmp L00487862
L00487964:
  _asm jmp L00487f06
  _asm jmp L00487974
L0048796e:
  _asm inc dword ptr [ebp - 0x1e4]
L00487974:
  _asm cmp dword ptr [ebp - 0x1e4], 0x27
  _asm jge L00487cd3
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov dword ptr [ebp - 0x1f0], eax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x500]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fe]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fc]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f4]
  _asm push eax
  _asm push 0
  _asm call FUN_004c3230
  _asm add esp, 0x20
  _asm test eax, eax
  _asm je L00487c41
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f4]
  _asm mov ecx, dword ptr [ebp - 0x1e4]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4fc], ax
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f6]
  _asm mov ecx, dword ptr [ebp - 0x1e4]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4fe], ax
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x4f8]
  _asm mov ecx, dword ptr [ebp - 0x1e4]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x500], ax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L00487c41
  _asm mov eax, dword ptr [ebp - 0x1e4]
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
  _asm mov al, byte ptr [eax*4 + 0x69f2a8]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jl L00487c41
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fe]
  _asm add eax, 5
  _asm mov ecx, dword ptr [ebp - 0x1e4]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x4fe], ax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fe]
  _asm cmp eax, 0x3c
  _asm jl L00487c41
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4fe], 0
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm inc word ptr [eax + ecx + 0x4fc]
L00487c41:
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4fc], 0x270f
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4fe], 0x270f
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x500], 0x270f
  _asm mov eax, dword ptr [ebp - 0x1ec]
  _asm dec eax
  _asm mov ecx, dword ptr [ebp - 0x1e4]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x502], ax
  _asm jmp L0048796e
L00487cd3:
  _asm mov dword ptr [ebp - 0x1f4], 0
  _asm jmp L00487ce8
L00487ce2:
  _asm inc dword ptr [ebp - 0x1f4]
L00487ce8:
  _asm cmp dword ptr [ebp - 0x1f4], 0x27
  _asm jge L00487d8a
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fc]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*4 - 0x1d4], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4fe]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*4 - 0x1d0], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x500]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*4 - 0x1cc], eax
  _asm jmp L00487ce2
L00487d8a:
  _asm mov dword ptr [ebp - 0x1e4], 0
  _asm jmp L00487d9f
L00487d99:
  _asm inc dword ptr [ebp - 0x1e4]
L00487d9f:
  _asm cmp dword ptr [ebp - 0x1e4], 0x27
  _asm jge L00487f06
  _asm mov dword ptr [ebp - 0x1e8], 0x2710
  _asm mov eax, dword ptr [ebp - 0x1e8]
  _asm mov dword ptr [ebp - 0x1e0], eax
  _asm mov eax, dword ptr [ebp - 0x1e0]
  _asm mov dword ptr [ebp - 0x1dc], eax
  _asm mov dword ptr [ebp - 0x1f4], 0
  _asm jmp L00487de3
L00487ddd:
  _asm inc dword ptr [ebp - 0x1f4]
L00487de3:
  _asm cmp dword ptr [ebp - 0x1f4], 0x27
  _asm jge L00487e9f
  _asm mov eax, dword ptr [ebp - 0x1e8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1e0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1dc]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1cc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1d0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1d4]
  _asm push eax
  _asm push 0
  _asm call FUN_004c3230
  _asm add esp, 0x20
  _asm test eax, eax
  _asm je L00487e9a
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov dword ptr [ebp - 0x1f8], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1d4]
  _asm mov dword ptr [ebp - 0x1dc], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1d0]
  _asm mov dword ptr [ebp - 0x1e0], eax
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm lea eax, [eax + eax*2]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x1cc]
  _asm mov dword ptr [ebp - 0x1e8], eax
L00487e9a:
  _asm jmp L00487ddd
L00487e9f:
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm mov ecx, dword ptr [ebp - 0x1f8]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x502], ax
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp + eax*4 - 0x1d4], 0x2710
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp + eax*4 - 0x1d0], 0x2710
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp + eax*4 - 0x1cc], 0x2710
  _asm jmp L00487d99
L00487f06:
  ;
}
