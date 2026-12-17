// MATCH: exact
// Oracle function at virtual address 0x0052abb0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_0069c994;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00407d40();
int FUN_004087b0();
int FUN_0040bd30();
int FUN_00411d80();
int FUN_004c3230();
int sprintf();
int strcpy();

int FUN_0052abb0()
{
  unsigned char local_pad[192];

  _asm mov dword ptr [ebp - 0x10], 0x32
  _asm mov dword ptr [ebp - 0xc], 0xc8
  _asm mov dword ptr [ebp - 8], 0x15e
  _asm mov dword ptr [ebp - 4], 0x1f4
  _asm mov dword ptr [ebp - 0x7c], 0x17
  _asm mov dword ptr [ebp - 0x78], 0x17
  _asm mov dword ptr [ebp - 0x74], 0x14
  _asm mov dword ptr [ebp - 0x70], 0x14
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov dword ptr [ebp - 0x9c], eax
  _asm mov dword ptr [ebp - 0x54], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm shl eax, 3
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x66e540
  _asm mov dword ptr [ebp - 0x80], eax
  _asm mov word ptr [ebp - 0x50], 0
  _asm mov word ptr [ebp - 0x4e], 0
  _asm mov word ptr [ebp - 0x4c], 0
  _asm mov word ptr [ebp - 0x4a], 0
  _asm mov word ptr [ebp - 0x48], 0
  _asm mov byte ptr [ebp - 0x46], 0
  _asm mov byte ptr [ebp - 0x45], 0
  _asm mov word ptr [ebp - 0x60], 0
  _asm mov word ptr [ebp - 0x5e], 0x270f
  _asm mov word ptr [ebp - 0x5c], 0x270f
  _asm mov word ptr [ebp - 0x5a], 0x270f
  _asm mov word ptr [ebp - 0x58], 0x270f
  _asm mov byte ptr [ebp - 0x56], 0
  _asm mov byte ptr [ebp - 0x55], 0
  _asm push 0x104
  _asm push 0x71c568
  _asm call FUN_00411d80
  _asm add esp, 8
  _asm push 0x60
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2766
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xac], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x9c]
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
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 4
  _asm push 0x12
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm sub eax, 0x12
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2764
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b6f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm mov dword ptr [ebp - 0x94], 0
  _asm jmp L0052ad94
L0052ad8e:
  _asm inc dword ptr [ebp - 0x94]
L0052ad94:
  _asm cmp dword ptr [ebp - 0x94], 4
  _asm jge L0052ae32
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm push 0
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x10]
  _asm sub eax, 0x12
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xbc], 0x6dace0
  _asm push 0
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x10]
  _asm add eax, 0x19
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052ad8e
L0052ae32:
  _asm mov dword ptr [ebp - 0x94], 0
  _asm jmp L0052ae47
L0052ae41:
  _asm inc dword ptr [ebp - 0x94]
L0052ae47:
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x94]
  _asm jle L0052aeeb
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm mov al, byte ptr [eax + 0xb]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0052aee2
  _asm movsx eax, word ptr [ebp - 0x58]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x5a]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x5c]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 4]
  _asm push eax
  _asm push 0
  _asm call FUN_004c3230
  _asm add esp, 0x20
  _asm test eax, eax
  _asm je L0052aee2
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm mov dword ptr [ebp - 0x54], eax
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm lea ecx, [ebp - 0x60]
  _asm mov edx, dword ptr [eax]
  _asm mov dword ptr [ecx], edx
  _asm mov edx, dword ptr [eax + 4]
  _asm mov dword ptr [ecx + 4], edx
  _asm mov eax, dword ptr [eax + 8]
  _asm mov dword ptr [ecx + 8], eax
L0052aee2:
  _asm add dword ptr [ebp - 0x80], 0xc
  _asm jmp L0052ae41
L0052aeeb:
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm shl eax, 3
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x66e540
  _asm add eax, 0xc
  _asm mov dword ptr [ebp - 0x80], eax
  _asm mov dword ptr [ebp - 0x98], 0
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov dword ptr [ebp - 0x6c], eax
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x10]
  _asm mov dword ptr [ebp - 0x84], eax
  _asm mov dword ptr [ebp - 0x88], 0x39
  _asm mov dword ptr [ebp - 0x94], 1
  _asm jmp L0052af4a
L0052af44:
  _asm inc dword ptr [ebp - 0x94]
L0052af4a:
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x94]
  _asm jle L0052b281
  _asm cmp dword ptr [ebp - 0x94], 0
  _asm je L0052b27c
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm cmp dword ptr [ebp - 0x54], eax
  _asm jne L0052af9f
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm jmp L0052afa6
L0052af9f:
  _asm mov byte ptr DAT_006dd4f8, 0xb
L0052afa6:
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm push 0x71c574
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0x84]
  _asm push 0
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052b0da
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm shl eax, 3
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [eax + eax*2]
  _asm movsx eax, word ptr [eax + eax*4 + 0x66e548]
  _asm mov ecx, dword ptr [ebp - 0x80]
  _asm movsx ecx, word ptr [ecx + 8]
  _asm add eax, ecx
  _asm mov dword ptr [ebp - 0xa4], eax
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm shl eax, 3
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [eax + eax*2]
  _asm movsx eax, word ptr [eax + eax*4 + 0x66e546]
  _asm mov ecx, dword ptr [ebp - 0x80]
  _asm movsx ecx, word ptr [ecx + 6]
  _asm add eax, ecx
  _asm mov dword ptr [ebp - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm shl eax, 3
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [eax + eax*2]
  _asm movsx eax, word ptr [eax + eax*4 + 0x66e544]
  _asm mov ecx, dword ptr [ebp - 0x80]
  _asm movsx ecx, word ptr [ecx + 4]
  _asm add eax, ecx
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm cmp dword ptr [ebp - 0xa4], 0x3e8
  _asm jl L0052b081
  _asm sub dword ptr [ebp - 0xa4], 0x3e8
  _asm inc dword ptr [ebp - 0xa0]
L0052b081:
  _asm cmp dword ptr [ebp - 0xa0], 0x3c
  _asm jl L0052b09b
  _asm sub dword ptr [ebp - 0xa0], 0x3c
  _asm inc dword ptr [ebp - 0xa8]
L0052b09b:
  _asm cmp dword ptr [ebp - 0xa8], 0x3c
  _asm jl L0052b0af
  _asm sub dword ptr [ebp - 0xa8], 0x3c
L0052b0af:
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm push 0x71c578
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm jmp L0052b103
L0052b0da:
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 4]
  _asm push eax
  _asm push 0x71c588
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L0052b103:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm add eax, 0x19
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm mov al, byte ptr [eax + 0xb]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0052b188
  _asm cmp dword ptr [ebp - 0x94], 0
  _asm jne L0052b166
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm add eax, 0x5a
  _asm push eax
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052b188
L0052b166:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm add eax, 0x5a
  _asm push eax
  _asm lea eax, [ebp - 0x90]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052b188:
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 8]
  _asm movsx ecx, word ptr [ebp - 0x48]
  _asm add eax, ecx
  _asm mov word ptr [ebp - 0x48], ax
L0052b199:
  _asm movsx eax, word ptr [ebp - 0x48]
  _asm cmp eax, 0x3e8
  _asm jl L0052b1be
  _asm movsx eax, word ptr [ebp - 0x48]
  _asm sub eax, 0x3e8
  _asm mov word ptr [ebp - 0x48], ax
  _asm inc word ptr [ebp - 0x4a]
  _asm jmp L0052b199
L0052b1be:
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 6]
  _asm movsx ecx, word ptr [ebp - 0x4a]
  _asm add eax, ecx
  _asm mov word ptr [ebp - 0x4a], ax
L0052b1cf:
  _asm movsx eax, word ptr [ebp - 0x4a]
  _asm cmp eax, 0x3c
  _asm jl L0052b1f0
  _asm movsx eax, word ptr [ebp - 0x4a]
  _asm sub eax, 0x3c
  _asm mov word ptr [ebp - 0x4a], ax
  _asm inc word ptr [ebp - 0x4c]
  _asm jmp L0052b1cf
L0052b1f0:
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm movsx eax, word ptr [eax + 4]
  _asm movsx ecx, word ptr [ebp - 0x4c]
  _asm add eax, ecx
  _asm mov word ptr [ebp - 0x4c], ax
L0052b201:
  _asm movsx eax, word ptr [ebp - 0x4c]
  _asm cmp eax, 0x3c
  _asm jl L0052b222
  _asm movsx eax, word ptr [ebp - 0x4c]
  _asm sub eax, 0x3c
  _asm mov word ptr [ebp - 0x4c], ax
  _asm inc word ptr [ebp - 0x4e]
  _asm jmp L0052b201
L0052b222:
  _asm add dword ptr [ebp - 0x80], 0xc
  _asm cmp dword ptr [ebp - 0x94], 0
  _asm je L0052b27c
  _asm inc dword ptr [ebp - 0x6c]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, dword ptr [ebp - 0x6c]
  _asm cmp dword ptr [ebp + eax*4 - 0x7c], ecx
  _asm jg L0052b275
  _asm mov dword ptr [ebp - 0x6c], 0
  _asm inc dword ptr [ebp - 0x98]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x10]
  _asm mov dword ptr [ebp - 0x84], eax
  _asm mov dword ptr [ebp - 0x88], 0x39
  _asm jmp L0052b27c
L0052b275:
  _asm add dword ptr [ebp - 0x88], 0x10
L0052b27c:
  _asm jmp L0052af44
L0052b281:
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jg L0052b2c9
  _asm mov word ptr [ebp - 0x48], 0
  _asm mov ax, word ptr [ebp - 0x48]
  _asm mov word ptr [ebp - 0x4a], ax
  _asm mov ax, word ptr [ebp - 0x4a]
  _asm mov word ptr [ebp - 0x4c], ax
  _asm mov ax, word ptr [ebp - 0x4c]
  _asm mov word ptr [ebp - 0x4e], ax
L0052b2c9:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2765
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc0], 0x6dace0
  _asm movsx eax, word ptr [ebp - 0x48]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x4a]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x4c]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x4e]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm push 0
  _asm push 0x186
  _asm push 0x1bc
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052b334:
  ;
}
