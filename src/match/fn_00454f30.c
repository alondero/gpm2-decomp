// MATCH: exact
// Oracle function at virtual address 0x00454f30. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006e8ed0;
int FUN_004039a0();
int FUN_00407d40();
int FUN_004097f0();
int FUN_00456dc0();
int FUN_0045b510();
int FUN_0045b630();
int FUN_00476150();
int FUN_004c9950();
int sprintf();
int strcpy();
int strlen();
int strrchr();

int FUN_00454f30()
{
  unsigned char local_pad[104];

  _asm mov byte ptr [ebp - 0x30], 0
  _asm mov byte ptr [ebp - 0x2f], 0
  _asm mov dword ptr [ebp - 4], 0xf
  _asm cmp dword ptr [ebp + 8], 0xb
  _asm jge L00454f67
  _asm mov eax, dword ptr [ebp + 8]
  _asm add eax, 5
  _asm mov dword ptr [ebp - 0x44], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm jmp L00454f77
L00454f67:
  _asm mov eax, dword ptr [ebp + 8]
  _asm sub eax, 6
  _asm mov dword ptr [ebp - 0x44], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
L00454f77:
  _asm cmp dword ptr [ebp + 8], 9
  _asm je L00454f95
  _asm cmp dword ptr [ebp + 8], 8
  _asm je L00454f95
  _asm cmp dword ptr [ebp + 8], 0x10
  _asm jne L00454f9a
L00454f95:
  _asm jmp L00455594
L00454f9a:
  _asm cmp dword ptr [ebp + 8], 0xa
  _asm jne L00454faf
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm sub dword ptr [ebp - 0x44], 2
L00454faf:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm sub eax, 0xe
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov ebx, dword ptr [eax + 0x692f74]
  _asm add ebx, 0x1e
  _asm push 0
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sar eax, 1
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm je L0045506d
  _asm push 2
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x40], eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b630
  _asm add esp, 0x14
  _asm push eax
  _asm push 0x717808
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004550ac
L0045506d:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x48], eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm push 0
  _asm push 0
  _asm call FUN_0045b630
  _asm add esp, 0x14
  _asm push eax
  _asm push 0x71780c
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L004550ac:
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call strlen
  _asm add esp, 4
  _asm cmp eax, 0xc
  _asm jbe L004550ee
  _asm push 0x20
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call strrchr
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004550ee
  _asm push 0x20
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call strrchr
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x68], eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm mov byte ptr [eax], 0
L004550ee:
  _asm push 0
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sar eax, 1
  _asm mov dword ptr [ebp - 0x38], eax
  _asm movsx eax, word ptr DAT_00645d02
  _asm test eax, eax
  _asm je L00455121
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm jne L004553fd
L00455121:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm cmp eax, dword ptr DAT_0069c994
  _asm je L004553fd
  _asm cmp dword ptr [ebp + 8], 0xa
  _asm je L004553fd
  _asm movsx eax, byte ptr DAT_006dd4f8
  _asm mov dword ptr [ebp - 0x50], eax
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm jne L0045519f
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x34], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x40], eax
  _asm jmp L004552b7
L0045519f:
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0045b630
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x64], 0
  _asm jmp L004551ce
L004551cb:
  _asm inc dword ptr [ebp - 0x64]
L004551ce:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x64]
  _asm jle L00455227
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 8]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x64]
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x34]
  _asm jne L00455222
  _asm jmp L00455227
L00455222:
  _asm jmp L004551cb
L00455227:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov dword ptr [ebp - 0x34], eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b630
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x64], 0
  _asm jmp L0045525a
L00455257:
  _asm inc dword ptr [ebp - 0x64]
L0045525a:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x64]
  _asm jle L004552b1
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 8]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x64]
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x40]
  _asm jne L004552ac
  _asm jmp L004552b1
L004552ac:
  _asm jmp L00455257
L004552b1:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov dword ptr [ebp - 0x40], eax
L004552b7:
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0045b510
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0x5c], eax
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b510
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0x58], eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm cmp dword ptr [ebp - 0x58], eax
  _asm jne L00455300
  _asm mov byte ptr [ebp - 0x30], 0x3d
  _asm jmp L00455325
L00455300:
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm cmp dword ptr [ebp - 0x58], eax
  _asm jle L00455315
  _asm mov byte ptr [ebp - 0x30], 0x2b
  _asm jmp L00455325
L00455315:
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm cmp dword ptr [ebp - 0x58], eax
  _asm jge L00455325
  _asm mov byte ptr [ebp - 0x30], 0x2d
L00455325:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x54], eax
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm add eax, 0x1e
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm add ecx, dword ptr [ebp - 0x38]
  _asm add ecx, 2
  _asm sub eax, ecx
  _asm inc eax
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm add eax, dword ptr [ebp - 0x38]
  _asm add eax, 0x21
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm add eax, 0x1e
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm add ecx, dword ptr [ebp - 0x38]
  _asm add ecx, 2
  _asm sub eax, ecx
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm add eax, dword ptr [ebp - 0x38]
  _asm add eax, 0x20
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov al, byte ptr [ebp - 0x50]
  _asm mov byte ptr DAT_006dd4f8, al
L004553fd:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm add eax, 0x1e
  _asm sub eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm lea eax, [ebp - 0x2c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp + 8], 0xa
  _asm je L00455594
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm je L00455594
  _asm push 4
  _asm push 0x64
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c994
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*2]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47ae]
  _asm push eax
  _asm push 8
  _asm push 0x44
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm add eax, 0xe
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm sub eax, 6
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b630
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x3c], 0
  _asm jmp L004554cd
L004554ca:
  _asm inc dword ptr [ebp - 0x3c]
L004554cd:
  _asm cmp dword ptr [ebp - 0x3c], 0x10
  _asm jge L00455517
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0x3c]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x34]
  _asm jne L00455512
  _asm jmp L00455517
L00455512:
  _asm jmp L004554ca
L00455517:
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm mov dword ptr [ebp - 0x34], eax
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045b510
  _asm add esp, 0xc
  _asm mov ecx, 0xa
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x34], eax
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm cmp eax, 9
  _asm jl L0045554f
  _asm mov eax, 9
L0045554f:
  _asm test eax, eax
  _asm jg L00455559
  _asm xor eax, eax
L00455559:
  _asm mov dword ptr [ebp - 0x34], eax
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm add eax, 0xe2e0
  _asm push eax
  _asm push 0x2c
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm sub eax, 7
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
L00455594:
  ;
}
