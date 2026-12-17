// MATCH: exact
// Oracle function at virtual address 0x004efa60. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern int DAT_007208a0;
int FUN_00409dc0();
int FUN_0044d760();
int FUN_0044ead0();
int FUN_00450ad0();
int FUN_00472f60();
int FUN_00473050();
int FUN_00473090();
int FUN_004731c0();
int FUN_004c3df0();
int FUN_004de2e0();
int FUN_004ef350();
int FUN_004efe60();
int FUN_004f2e30();

int FUN_004efa60()
{
  unsigned char local_pad[24];

  _asm mov eax, dword ptr DAT_00717610
  _asm mov dword ptr [ebp - 0x18], eax
  _asm jmp L004efe3a
L004efa76:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm je L004efa90
  _asm push 0
  _asm call FUN_00409dc0
  _asm add esp, 4
L004efa90:
  _asm jmp L004efe53
L004efa95:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jne L004efb22
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2221
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 8], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22e3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L004efb41
L004efb22:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm jne L004efb3c
  _asm call FUN_004c3df0
  _asm jmp L004efb41
L004efb3c:
  _asm call FUN_004ef350
L004efb41:
  _asm jmp L004efe53
L004efb46:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L004efb6c
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm jmp L004efb7d
L004efb6c:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0x10], eax
L004efb7d:
  _asm cmp dword ptr [ebp - 0x10], 0x64
  _asm jle L004efb91
  _asm call FUN_00450ad0
  _asm jmp L004efba8
L004efb91:
  _asm mov eax, dword ptr DAT_00717610
  _asm sub eax, 2
  _asm mov dword ptr DAT_0069c998, eax
  _asm push 3
  _asm call FUN_004f2e30
  _asm add esp, 4
L004efba8:
  _asm jmp L004efe53
  _asm cmp dword ptr DAT_00717610, 7
  _asm jl L004efcbc
  _asm cmp dword ptr DAT_00717610, 0xb
  _asm jg L004efcbc
  _asm mov eax, dword ptr DAT_00717610
  _asm sub eax, 7
  _asm mov dword ptr [ebp - 4], eax
  _asm push 0
  _asm mov eax, dword ptr DAT_00717610
  _asm push eax
  _asm call FUN_004731c0
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004efc1c
  _asm push 0
  _asm mov eax, dword ptr DAT_00717610
  _asm push eax
  _asm call FUN_00472f60
  _asm add esp, 8
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eb45], 0xa
  _asm jmp L004efcad
L004efc1c:
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004efe60
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004efca8
  _asm push 0
  _asm mov eax, dword ptr DAT_00717610
  _asm push eax
  _asm push 0xb
  _asm push 7
  _asm call FUN_00473050
  _asm add esp, 0x10
  _asm mov al, byte ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb44], al
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb45], al
  _asm jmp L004efcad
L004efca8:
  _asm jmp L004efe53
L004efcad:
  _asm push 0
  _asm call FUN_0044ead0
  _asm add esp, 4
  _asm jmp L004efe53
L004efcbc:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L004efce2
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0x14], eax
  _asm jmp L004efcf3
L004efce2:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0x14], eax
L004efcf3:
  _asm cmp dword ptr [ebp - 0x14], 0x64
  _asm jge L004efe2b
  _asm mov eax, dword ptr DAT_00717610
  _asm sub eax, 2
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004efe60
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004efe26
  _asm mov al, byte ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb44], al
  _asm push 0
  _asm push 0
  _asm push 0xb
  _asm push 7
  _asm call FUN_00473090
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb45]
  _asm and eax, 0xff
  _asm cmp eax, 6
  _asm jge L004efde4
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb45], al
  _asm push 0
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm and eax, 0xff
  _asm add eax, 7
  _asm push eax
  _asm call FUN_00472f60
  _asm add esp, 8
L004efde4:
  _asm push -1
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb44]
  _asm and eax, 0xff
  _asm push eax
  _asm push 5
  _asm push 0xe
  _asm push 0
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
  _asm push 0
  _asm call FUN_0044ead0
  _asm add esp, 4
L004efe26:
  _asm jmp L004efe30
L004efe2b:
  _asm call FUN_00450ad0
L004efe30:
  _asm jmp L004efe53
  _asm jmp L004efe53
L004efe3a:
  _asm cmp dword ptr [ebp - 0x18], 0
  _asm je L004efa76
  _asm cmp dword ptr [ebp - 0x18], 1
  _asm je L004efa95
  _asm jmp L004efb46
L004efe53:
  ;
}
