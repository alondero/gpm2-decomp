// MATCH: exact
// Oracle function at virtual address 0x0040b590. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_0044d760();
int sprintf();
int strcpy();

int FUN_0040b590()
{
  unsigned char local_pad[656];

  _asm mov dword ptr [ebp - 0x134], 0
  _asm mov dword ptr [ebp - 0x208], 0
  _asm mov dword ptr [ebp - 0x19c], 0
  _asm mov dword ptr [ebp - 0x270], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm cmp dword ptr [ebp + 0xc], 1
  _asm jne L0040b6e8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21f1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x274], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x274]
  _asm push eax
  _asm lea eax, [ebp - 0x26c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21f3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x278], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x278]
  _asm push eax
  _asm lea eax, [ebp - 0x200]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21f2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x27c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x27c]
  _asm push eax
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21f4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x280], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm push eax
  _asm lea eax, [ebp - 0x198]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x21f0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x204], 0x6e8a00
  _asm jmp L0040b7f6
L0040b6e8:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21eb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x284], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm push eax
  _asm lea eax, [ebp - 0x26c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21ed
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x288], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm push eax
  _asm lea eax, [ebp - 0x200]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x28c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x28c]
  _asm push eax
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21ee
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x290], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x290]
  _asm push eax
  _asm lea eax, [ebp - 0x198]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x21ec
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x204], 0x6e8a00
L0040b7f6:
  _asm mov byte ptr [ebp - 0x130], 0
  _asm cmp dword ptr [ebp + 8], -1
  _asm jle L0040b9ad
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L0040b870
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x26c]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L0040b870:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3c]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L0040b8d9
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x200]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L0040b8d9:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L0040b93f
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L0040b93f:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb37]
  _asm and eax, 0xff
  _asm cmp eax, 4
  _asm jne L0040b9a8
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x198]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L0040b9a8:
  _asm jmp L0040bba3
L0040b9ad:
  _asm mov dword ptr [ebp + 8], 0
  _asm jmp L0040b9bc
L0040b9b9:
  _asm inc dword ptr [ebp + 8]
L0040b9bc:
  _asm cmp dword ptr [ebp + 8], 0xd
  _asm jge L0040bba3
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0040bb9e
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L0040ba5c
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x26c]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L0040bb9e
L0040ba5c:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3c]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L0040baca
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x200]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L0040bb9e
L0040baca:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L0040bb35
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L0040bb9e
L0040bb35:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb37]
  _asm and eax, 0xff
  _asm cmp eax, 4
  _asm jne L0040bb9e
  _asm mov eax, dword ptr [ebp + 8]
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
  _asm lea eax, [ebp - 0x198]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L0040bb9e:
  _asm jmp L0040b9b9
L0040bba3:
  _asm movsx eax, byte ptr [ebp - 0x130]
  _asm test eax, eax
  _asm je L0040bbdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm xor al, al
  _asm jmp L0040bbe3
  _asm jmp L0040bbe3
L0040bbdc:
  _asm mov al, 1
  _asm jmp L0040bbe3
L0040bbe3:
  ;
}
