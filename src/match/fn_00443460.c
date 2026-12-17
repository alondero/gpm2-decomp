// MATCH: exact
// Oracle function at virtual address 0x00443460. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00589fdc;
extern int DAT_00645d02;
extern int DAT_0066d1a4;
extern int DAT_006973d8;
extern int DAT_006973d9;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern int DAT_007208a0;
int FUN_0040bd30();
int FUN_0043cc80();
int FUN_004428c0();
int FUN_00442a60();
int FUN_00443160();
int FUN_00443f30();
int FUN_0044d6a0();
int FUN_0044d760();
int FUN_0046a170();
int FUN_00475390();
int FUN_0049d850();
int FUN_004a6370();
int FUN_004a63b0();
int FUN_00518d50();
int sprintf();

int FUN_00443460()
{
  unsigned char local_pad[244];

  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov ecx, 5
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm cdq
  _asm idiv ecx
  _asm lea eax, [edx + edx*8]
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x21
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov ecx, 5
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm cdq
  _asm idiv ecx
  _asm and eax, 3
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x32
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov eax, dword ptr DAT_00717610
  _asm mov dword ptr [ebp - 0xf4], eax
  _asm jmp L00443874
  _asm jmp L004438a0
L004434ce:
  _asm movsx eax, word ptr DAT_00645d02
  _asm test eax, eax
  _asm jne L00443526
  _asm mov al, byte ptr DAT_006973d8
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb58], al
  _asm mov al, byte ptr DAT_006973d9
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb59], al
  _asm jmp L004436e5
L00443526:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00443160
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xd8]
  _asm cmp dword ptr [eax*4 + 0x69f4ec], ecx
  _asm jb L0044366c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1da6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xdc], 0x6dace0
  _asm push 0x7d0
  _asm call FUN_004a63b0
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1d9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6e8a00
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 6
  _asm jne L00443667
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00443160
  _asm add esp, 8
  _asm push eax
  _asm push 0x15
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm push eax
  _asm push 1
  _asm call FUN_00518d50
  _asm add esp, 8
L00443667:
  _asm jmp L004436e0
L0044366c:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x21ea
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x21e9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm push 0
  _asm push 0
  _asm call FUN_00518d50
  _asm add esp, 8
L004436e0:
  _asm jmp L004438a0
L004436e5:
  _asm movsx eax, word ptr DAT_00645d02
  _asm test eax, eax
  _asm jne L0044371f
  _asm push 0x63
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm cmp dword ptr DAT_0069c998, 0
  _asm jne L00443715
  _asm call FUN_0043cc80
  _asm jmp L0044371a
L00443715:
  _asm call FUN_00443f30
L0044371a:
  _asm jmp L00443755
L0044371f:
  _asm cmp dword ptr DAT_0066d1a4, 1
  _asm jne L00443749
  _asm mov word ptr DAT_00645d02, 0
  _asm mov dword ptr DAT_00589fdc, 0
  _asm call FUN_0046a170
  _asm jmp L00443755
L00443749:
  _asm push 0
  _asm push 0
  _asm call FUN_00518d50
  _asm add esp, 8
L00443755:
  _asm jmp L004438a0
L0044375a:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 7
  _asm jne L004437f8
  _asm mov eax, dword ptr DAT_00717610
  _asm sub eax, 3
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00442a60
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004437f8
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2404
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b33
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L004438a0
L004437f8:
  _asm push 0x48
  _asm push 0x48
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm sub eax, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm sub eax, 4
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_00717610
  _asm sub eax, 3
  _asm mov byte ptr DAT_006973d8, al
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm mov al, byte ptr [eax*4 + 0x6b6604]
  _asm mov byte ptr DAT_006973d9, al
  _asm push 1
  _asm call FUN_004428c0
  _asm add esp, 4
  _asm push 0x48
  _asm push 0x48
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm sub eax, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm sub eax, 4
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L004438a0
  _asm jmp L004438a0
L00443874:
  _asm cmp dword ptr [ebp - 0xf4], 0
  _asm je L004438a0
  _asm cmp dword ptr [ebp - 0xf4], 1
  _asm je L004434ce
  _asm cmp dword ptr [ebp - 0xf4], 2
  _asm je L004436e5
  _asm jmp L0044375a
L004438a0:
  ;
}
