// MATCH: exact
// Oracle function at virtual address 0x004b20e0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006abbc6;
extern int DAT_006abf7c;
extern int DAT_006abfe6;
extern int DAT_006ac066;
extern int DAT_006b6040;
extern int DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00720620;
extern int DAT_007208a0;
int FUN_0044d760();
int FUN_00459eb0();
int FUN_0046ee00();
int FUN_004b24d0();
int FUN_004c1760();
int FUN_004c17b0();

int FUN_004b20e0()
{
  unsigned char local_pad[40];

  _asm mov dword ptr [ebp - 0x10], 0
  _asm mov dword ptr [ebp - 8], 0
  _asm mov eax, 0x6b4780
  _asm add eax, 0x17a0
  _asm mov dword ptr [ebp - 0x18], eax
  _asm push 0x90
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea edi, DAT_006b6040
  _asm lea esi, [eax + ecx + 0x6b4780]
  _asm mov ecx, 0x24
  _asm rep movsd
  _asm mov eax, 0x6b4780
  _asm add eax, 0x18c0
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4ec]
  _asm mov dword ptr DAT_006abf7c, eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f556]
  _asm mov dword ptr DAT_006abfe6, eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f5d6]
  _asm mov dword ptr DAT_006ac066, eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f136]
  _asm mov dword ptr DAT_006abbc6, eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_004b24d0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004c1760
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004b2264
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1af8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1c], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b87
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x20], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L004b24be
L004b2264:
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004c17b0
  _asm add esp, 8
  _asm mov eax, dword ptr DAT_006abbc6
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f136], eax
  _asm mov eax, dword ptr DAT_006abf7c
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f4ec], eax
  _asm mov eax, dword ptr DAT_006abfe6
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f556], eax
  _asm mov eax, dword ptr DAT_006ac066
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f5d6], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [eax + 0x2a]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x2a], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [eax + 0x16]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x16], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [eax + 0x18]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x18], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [eax + 0x1a]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x1a], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [eax + 0x2c]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x2c], ax
  _asm mov dword ptr [ebp - 0x14], 0
  _asm jmp L004b2353
L004b2350:
  _asm inc dword ptr [ebp - 0x14]
L004b2353:
  _asm cmp dword ptr [ebp - 0x14], 7
  _asm jge L004b2378
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [ecx + eax*2 + 0x1c]
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm mov edx, dword ptr [ebp - 0xc]
  _asm mov word ptr [edx + ecx*2 + 0x1c], ax
  _asm jmp L004b2350
L004b2378:
  _asm mov dword ptr [ebp - 0x14], 0
  _asm jmp L004b2387
L004b2384:
  _asm inc dword ptr [ebp - 0x14]
L004b2387:
  _asm cmp dword ptr [ebp - 0x14], 4
  _asm jge L004b23b0
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov al, byte ptr [eax + ecx + 0x89]
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm mov edx, dword ptr [ebp - 0xc]
  _asm mov byte ptr [ecx + edx + 0x89], al
  _asm jmp L004b2384
L004b23b0:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [eax + 0x72]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x72], ax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ax, word ptr [eax + 0x76]
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x76], ax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00459eb0
  _asm add esp, 8
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov word ptr [ecx + 0x74], ax
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea edi, [eax + ecx + 0x6b4780]
  _asm lea esi, DAT_006b6040
  _asm mov ecx, 0x24
  _asm rep movsd
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00459eb0
  _asm add esp, 8
  _asm mov ecx, dword ptr DAT_0069c994
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov edx, dword ptr DAT_0069c998
  _asm lea edx, [edx + edx*8]
  _asm shl edx, 4
  _asm mov word ptr [ecx + edx + 0x6b47f4], ax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0046ee00
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1af8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x24], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b96
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x28], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004b24be:
  _asm mov eax, 1
  _asm jmp L004b24c8
L004b24c8:
  ;
}
