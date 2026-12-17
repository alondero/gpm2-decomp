// MATCH: exact
// Oracle function at virtual address 0x0045a680. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645d02;
extern int DAT_006909e0;
extern int DAT_0069c99c;
extern int DAT_006dc7e0;
extern int DAT_006f7344;
extern int DAT_007153fc;
int FUN_00403340();
int FUN_00403460();
int FUN_00407de0();
int FUN_004091c0();
int FUN_00409670();
int FUN_00411d80();
int FUN_0045b1e0();
int sprintf();

int FUN_0045a680()
{
  unsigned char local_pad[132];

  _asm mov dword ptr [ebp - 0x78], 0
  _asm mov dword ptr [ebp - 0x80], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*4]
  _asm add eax, 0x69eb30
  _asm add eax, 0x63c
  _asm mov dword ptr [ebp - 4], eax
  _asm mov byte ptr [ebp - 0x70], 0
  _asm mov byte ptr [ebp - 0x6f], 0
  _asm mov byte ptr [ebp - 0x6e], 0
  _asm mov byte ptr [ebp - 0x6d], 0
  _asm mov byte ptr [ebp - 0x6c], 1
  _asm mov byte ptr [ebp - 0x6b], 1
  _asm mov byte ptr [ebp - 0x6a], 1
  _asm mov byte ptr [ebp - 0x69], 1
  _asm mov byte ptr [ebp - 0x68], 2
  _asm mov byte ptr [ebp - 0x67], 2
  _asm mov byte ptr [ebp - 0x66], 2
  _asm mov byte ptr [ebp - 0x65], 2
  _asm mov byte ptr [ebp - 0x64], 2
  _asm mov byte ptr [ebp - 0x63], 2
  _asm mov byte ptr [ebp - 0x62], 2
  _asm mov byte ptr [ebp - 0x61], 2
  _asm mov byte ptr [ebp - 0x48], 3
  _asm mov byte ptr [ebp - 0x47], 3
  _asm mov byte ptr [ebp - 0x46], 3
  _asm mov byte ptr [ebp - 0x45], 3
  _asm mov byte ptr [ebp - 0x44], 4
  _asm mov byte ptr [ebp - 0x43], 4
  _asm mov byte ptr [ebp - 0x42], 4
  _asm mov byte ptr [ebp - 0x41], 4
  _asm mov byte ptr [ebp - 0x40], 4
  _asm mov byte ptr [ebp - 0x3f], 4
  _asm mov byte ptr [ebp - 0x3e], 4
  _asm mov byte ptr [ebp - 0x3d], 4
  _asm mov byte ptr [ebp - 0x3c], 4
  _asm mov byte ptr [ebp - 0x3b], 4
  _asm mov byte ptr [ebp - 0x3a], 4
  _asm mov byte ptr [ebp - 0x39], 4
  _asm mov byte ptr [ebp - 0x58], 4
  _asm mov byte ptr [ebp - 0x57], 4
  _asm mov byte ptr [ebp - 0x56], 4
  _asm mov byte ptr [ebp - 0x55], 4
  _asm mov byte ptr [ebp - 0x54], 5
  _asm mov byte ptr [ebp - 0x53], 5
  _asm mov byte ptr [ebp - 0x52], 5
  _asm mov byte ptr [ebp - 0x51], 5
  _asm mov byte ptr [ebp - 0x50], 6
  _asm mov byte ptr [ebp - 0x4f], 6
  _asm mov byte ptr [ebp - 0x4e], 6
  _asm mov byte ptr [ebp - 0x4d], 6
  _asm mov byte ptr [ebp - 0x4c], 6
  _asm mov byte ptr [ebp - 0x4b], 6
  _asm mov byte ptr [ebp - 0x4a], 6
  _asm mov byte ptr [ebp - 0x49], 6
  _asm push 0x34
  _asm push 0x717968
  _asm call FUN_00411d80
  _asm add esp, 8
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 5
  _asm je L0045a7c0
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 7
  _asm je L0045a7c0
  _asm mov byte ptr DAT_007153fc, 1
L0045a7c0:
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm push 0x717974
  _asm lea eax, [ebp - 0x38]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xa500
  _asm mov eax, dword ptr DAT_006f7344
  _asm push eax
  _asm lea eax, [ebp - 0x38]
  _asm push eax
  _asm call FUN_00403340
  _asm add esp, 0xc
  _asm jmp L0045a7f6
L0045a7f3:
  _asm inc dword ptr [ebp - 0x78]
L0045a7f6:
  _asm cmp dword ptr [ebp - 0x78], 0x10
  _asm jge L0045a978
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jl L0045a828
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm sub eax, 8
  _asm mov dword ptr [ebp - 0x7c], eax
  _asm jmp L0045a835
L0045a828:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x7c], eax
L0045a835:
  _asm mov eax, dword ptr DAT_0069c99c
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0x78]
  _asm lea eax, [eax + eax*2]
  _asm cmp dword ptr [eax*2 + 0x6b2250], 0
  _asm jl L0045a933
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm cmp eax, 0x10
  _asm je L0045a933
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm cmp dword ptr DAT_006909e0, eax
  _asm jne L0045a889
  _asm mov dword ptr [ebp - 0x74], 0xb
  _asm mov dword ptr [ebp - 0x84], 0
  _asm jmp L0045a89a
L0045a889:
  _asm mov dword ptr [ebp - 0x74], 0xa
  _asm mov dword ptr [ebp - 0x84], 0x700
L0045a89a:
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm mov al, byte ptr [ebp + eax - 0x58]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x78]
  _asm and ecx, 0xfffffffc
  _asm sar ecx, 0
  _asm mov edx, ecx
  _asm add ecx, ecx
  _asm sub ecx, edx
  _asm add eax, dword ptr [ecx + 0x7176c8]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm mov al, byte ptr [ebp + eax - 0x48]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x78]
  _asm and ecx, 3
  _asm mov edx, ecx
  _asm shl ecx, 4
  _asm add ecx, edx
  _asm lea ecx, [edx + ecx*4]
  _asm add eax, ecx
  _asm add eax, 0xb6
  _asm mov dword ptr [ebp - 0x5c], eax
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7344
  _asm push eax
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm add eax, eax
  _asm push eax
  _asm call FUN_00409670
  _asm add esp, 0x1c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm add eax, 0x2c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_00407de0
  _asm add esp, 0x1c
L0045a933:
  _asm inc dword ptr [ebp - 4]
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jl L0045a973
  _asm cmp dword ptr [ebp - 0x80], 0
  _asm jne L0045a973
  _asm push 1
  _asm push 0xa500
  _asm mov eax, dword ptr DAT_006f7344
  _asm push eax
  _asm lea eax, [ebp - 0x38]
  _asm push eax
  _asm call FUN_00403460
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x80], 1
L0045a973:
  _asm jmp L0045a7f3
L0045a978:
  _asm mov dword ptr [ebp - 0x78], 0
  _asm jmp L0045a987
L0045a984:
  _asm inc dword ptr [ebp - 0x78]
L0045a987:
  _asm cmp dword ptr [ebp - 0x78], 0x10
  _asm jge L0045aa6d
  _asm mov eax, dword ptr DAT_0069c99c
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0x78]
  _asm lea eax, [eax + eax*2]
  _asm cmp dword ptr [eax*2 + 0x6b2250], 0
  _asm jl L0045aa68
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0x78]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, 0x10
  _asm je L0045aa68
  _asm mov eax, dword ptr DAT_0069c99c
  _asm movsx eax, byte ptr [eax + 0x69ced4]
  _asm cmp eax, dword ptr [ebp - 0x78]
  _asm jge L0045aa68
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm mov al, byte ptr [ebp + eax - 0x48]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x78]
  _asm and ecx, 3
  _asm mov edx, ecx
  _asm shl ecx, 4
  _asm add ecx, edx
  _asm lea ecx, [edx + ecx*4]
  _asm add eax, ecx
  _asm add eax, 0xb6
  _asm mov dword ptr [ebp - 0x5c], eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm mov al, byte ptr [ebp + eax - 0x58]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x78]
  _asm and ecx, 0xfffffffc
  _asm sar ecx, 0
  _asm mov edx, ecx
  _asm add ecx, ecx
  _asm sub ecx, edx
  _asm add eax, dword ptr [ecx + 0x7176c8]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm push 0x6b9560
  _asm push 0x24
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm add eax, 9
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm add eax, 0xf
  _asm push eax
  _asm push 2
  _asm call FUN_004091c0
  _asm add esp, 0x18
L0045aa68:
  _asm jmp L0045a984
L0045aa6d:
  _asm push 0
  _asm push 0
  _asm call FUN_0045b1e0
  _asm add esp, 8
L0045aa79:
  ;
}
