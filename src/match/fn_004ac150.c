// MATCH: exact
// Oracle function at virtual address 0x004ac150. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0053e1ac;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_0061b264;
extern int DAT_0061b338;
extern int DAT_0061b33c;
extern int DAT_0066dc37;
extern int DAT_0067d9d6;
extern int DAT_006e8ee8;
extern int DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071b630;
extern int DAT_007208a0;
int FUN_00406e20();
int FUN_004078a0();
int FUN_004078d0();
int FUN_0040d760();
int FUN_0044d760();
int FUN_00487760();
int FUN_004a8720();
int FUN_004accc0();
int FUN_004ad080();
int FUN_004ad420();
int FUN_004ad480();
int FUN_004ad4e0();
int FUN_004ad7e0();
int FUN_004b2640();
int FUN_004b26f0();
int FUN_004b28a0();
int FUN_004f4b30();
int FUN_00506c40();
int FUN_00509e50();
int FUN_0050a340();
int _chdir();
int _chdrive();
int sprintf();
int strcmp();
int strcpy();
int strrchr();

int FUN_004ac150()
{
  unsigned char local_pad[476];

  _asm mov dword ptr [ebp - 0xd8], 4
  _asm mov dword ptr [ebp - 0xc], 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm mov dword ptr [ebp - 8], eax
  _asm mov dword ptr [ebp - 4], 1
  _asm call FUN_004078a0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm test eax, eax
  _asm je L004ac1a3
  _asm cmp dword ptr [ebp + 8], 1
  _asm jne L004ac1a3
  _asm mov dword ptr [ebp + 8], 0x80
L004ac1a3:
  _asm cmp dword ptr [ebp + 8], 9
  _asm je L004ac1ba
  _asm cmp dword ptr [ebp + 8], 0x400
  _asm jne L004ac1c8
L004ac1ba:
  _asm mov dword ptr [ebp - 4], 0
  _asm mov dword ptr [ebp + 8], 8
L004ac1c8:
  _asm push 0x718dd0
  _asm call FUN_004b2640
  _asm add esp, 4
  _asm push 0x718fe0
  _asm push 0x718dd0
  _asm call strcmp
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004ac20d
  _asm push 0x6dd3f0
  _asm push 0x718fe8
  _asm lea eax, [ebp - 0x1a0]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004ac25a
L004ac20d:
  _asm push 0x718dd0
  _asm lea eax, [ebp - 0x1a0]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x5c
  _asm lea eax, [ebp - 0x1a0]
  _asm push eax
  _asm call strrchr
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004ac25a
  _asm push 0x5c
  _asm lea eax, [ebp - 0x1a0]
  _asm push eax
  _asm call strrchr
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x1a4], eax
  _asm mov eax, dword ptr [ebp - 0x1a4]
  _asm mov byte ptr [eax], 0
L004ac25a:
  _asm lea eax, [ebp - 0x1a0]
  _asm push eax
  _asm call _chdir
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_0061b264
  _asm push eax
  _asm call _chdrive
  _asm add esp, 4
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L004ac28f
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm movsx eax, byte ptr [eax]
  _asm test eax, eax
  _asm jne L004ac418
L004ac28f:
  _asm mov dword ptr [ebp - 0xc], 1
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 0x1d4], eax
  _asm jmp L004ac362
L004ac2a4:
  _asm mov eax, dword ptr DAT_0061b264
  _asm push eax
  _asm call _chdrive
  _asm add esp, 4
  _asm push 0x718dd0
  _asm call _chdir
  _asm add esp, 4
  _asm push 0x718ff4
  _asm push 0x718dd0
  _asm call strcmp
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004ac2fd
  _asm push 0x718ffc
  _asm push 0x718cc8
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x719004
  _asm call _chdir
  _asm add esp, 4
  _asm jmp L004ac30f
L004ac2fd:
  _asm push 0x718dd0
  _asm push 0x718cc8
  _asm call strcpy
  _asm add esp, 8
L004ac30f:
  _asm jmp L004ac413
L004ac314:
  _asm mov eax, dword ptr DAT_0061b338
  _asm push eax
  _asm call _chdrive
  _asm add esp, 4
  _asm push 0x718ed8
  _asm call _chdir
  _asm add esp, 4
  _asm push 0x718ed8
  _asm push 0x718cc8
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004ac413
L004ac346:
  _asm push 0x719010
  _asm push 0x718cc8
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004ac413
  _asm jmp L004ac413
L004ac362:
  _asm cmp dword ptr [ebp - 0x1d4], 8
  _asm jg L004ac3a1
  _asm je L004ac2a4
  _asm cmp dword ptr [ebp - 0x1d4], 1
  _asm je L004ac2a4
  _asm cmp dword ptr [ebp - 0x1d4], 2
  _asm je L004ac314
  _asm cmp dword ptr [ebp - 0x1d4], 4
  _asm je L004ac2a4
  _asm jmp L004ac413
L004ac3a1:
  _asm cmp dword ptr [ebp - 0x1d4], 0x20
  _asm jg L004ac3c6
  _asm je L004ac2a4
  _asm cmp dword ptr [ebp - 0x1d4], 0x10
  _asm je L004ac314
  _asm jmp L004ac413
L004ac3c6:
  _asm cmp dword ptr [ebp - 0x1d4], 0x80
  _asm jg L004ac3ee
  _asm je L004ac2a4
  _asm cmp dword ptr [ebp - 0x1d4], 0x40
  _asm je L004ac2a4
  _asm jmp L004ac413
L004ac3ee:
  _asm cmp dword ptr [ebp - 0x1d4], 0x100
  _asm je L004ac346
  _asm cmp dword ptr [ebp - 0x1d4], 0x200
  _asm je L004ac346
  _asm jmp L004ac413
L004ac413:
  _asm jmp L004ac429
L004ac418:
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm push 0x718cc8
  _asm call strcpy
  _asm add esp, 8
L004ac429:
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L004ac460
  _asm push 0x719018
  _asm push 0x718dd0
  _asm call strcmp
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004ac459
  _asm mov dword ptr [ebp - 0xc], 0
  _asm jmp L004ac460
L004ac459:
  _asm mov dword ptr [ebp - 0xc], 1
L004ac460:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_004ad080
  _asm add esp, 8
  _asm cmp dword ptr [ebp - 0xc], 1
  _asm jne L004ac5c8
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 0x1d8], eax
  _asm jmp L004ac517
L004ac48a:
  _asm push 0x53e258
  _asm push 0x718cc8
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_004ad480
  _asm add esp, 0xc
  _asm test eax, eax
  _asm jne L004ac4b6
  _asm mov dword ptr [ebp + 8], 0
  _asm jmp L004ac4c9
L004ac4b6:
  _asm mov eax, dword ptr DAT_0053e1ac
  _asm push eax
  _asm push 0x718cc8
  _asm call strcpy
  _asm add esp, 8
L004ac4c9:
  _asm jmp L004ac5c8
L004ac4ce:
  _asm push 0x53e258
  _asm push 0x718cc8
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_004ad420
  _asm add esp, 0xc
  _asm test eax, eax
  _asm jne L004ac4fa
  _asm mov dword ptr [ebp + 8], 0
  _asm jmp L004ac50d
L004ac4fa:
  _asm mov eax, dword ptr DAT_0053e1ac
  _asm push eax
  _asm push 0x718cc8
  _asm call strcpy
  _asm add esp, 8
L004ac50d:
  _asm jmp L004ac5c8
  _asm jmp L004ac5c8
L004ac517:
  _asm cmp dword ptr [ebp - 0x1d8], 4
  _asm jg L004ac549
  _asm je L004ac48a
  _asm cmp dword ptr [ebp - 0x1d8], 1
  _asm jl L004ac5c8
  _asm cmp dword ptr [ebp - 0x1d8], 2
  _asm jle L004ac48a
  _asm jmp L004ac5c8
L004ac549:
  _asm cmp dword ptr [ebp - 0x1d8], 0x10
  _asm jg L004ac56e
  _asm je L004ac4ce
  _asm cmp dword ptr [ebp - 0x1d8], 8
  _asm je L004ac4ce
  _asm jmp L004ac5c8
L004ac56e:
  _asm cmp dword ptr [ebp - 0x1d8], 0x40
  _asm jg L004ac593
  _asm je L004ac48a
  _asm cmp dword ptr [ebp - 0x1d8], 0x20
  _asm je L004ac4ce
  _asm jmp L004ac5c8
L004ac593:
  _asm cmp dword ptr [ebp - 0x1d8], 0x80
  _asm je L004ac48a
  _asm cmp dword ptr [ebp - 0x1d8], 0x100
  _asm je L004ac48a
  _asm cmp dword ptr [ebp - 0x1d8], 0x200
  _asm je L004ac4ce
  _asm jmp L004ac5c8
L004ac5c8:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 0x1dc], eax
  _asm jmp L004aca1a
L004ac5d6:
  _asm push 0x6dd3f0
  _asm push 0x719020
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004ad7e0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm jne L004ac64e
  _asm push 0x718cc8
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004b26f0
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004ac644
  _asm mov dword ptr [ebp - 0xd8], 1
  _asm jmp L004ac64e
L004ac644:
  _asm mov dword ptr [ebp - 0xd8], 0
L004ac64e:
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm jne L004ac677
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004ac677
  _asm push 0x718cc8
  _asm push 0x718dd0
  _asm call strcpy
  _asm add esp, 8
L004ac677:
  _asm cmp dword ptr [ebp - 0xc], 1
  _asm je L004ac68b
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L004ac77e
L004ac68b:
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm jne L004ac705
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1175
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a8], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2409
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1ac], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1a8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1ac]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L004ac76d
L004ac705:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1175
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b0], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x240a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1b0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004ac76d:
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L004ac77e
  _asm mov dword ptr [ebp + 8], 1
L004ac77e:
  _asm jmp L004acacb
L004ac783:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm push 0x718cc8
  _asm call FUN_004ad7e0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm cmp dword ptr [ebp - 0xc], 1
  _asm je L004ac7b2
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L004ac8a5
L004ac7b2:
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm jne L004ac82c
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1175
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b8], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2409
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1bc], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1b8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1bc]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L004ac894
L004ac82c:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1175
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1c0], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x240a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1c4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1c4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004ac894:
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L004ac8a5
  _asm mov dword ptr [ebp + 8], 1
L004ac8a5:
  _asm jmp L004acacb
L004ac8aa:
  _asm push 0x6dd3f0
  _asm push 0x719030
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm push 0x718cc8
  _asm call FUN_004b28a0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm je L004ac9f0
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004ad4e0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm jne L004ac94f
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L004ac92e
  _asm push 4
  _asm call FUN_00406e20
  _asm add esp, 4
L004ac92e:
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004ac94a
  _asm push 0x718cc8
  _asm push 0x718dd0
  _asm call strcpy
  _asm add esp, 8
L004ac94a:
  _asm jmp L004ac9f0
L004ac94f:
  _asm movsx eax, word ptr DAT_0061b33c
  _asm test eax, eax
  _asm jne L004ac96b
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004ac988
L004ac96b:
  _asm movsx eax, word ptr DAT_0061b33c
  _asm cmp eax, 1
  _asm jne L004ac9f0
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004ac9f0
L004ac988:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x17b4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1c8], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x17b3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1cc], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1cc]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004ac9f0:
  _asm jmp L004acacb
L004ac9f5:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm push 0x718cc8
  _asm call FUN_004ad4e0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm jmp L004acacb
  _asm jmp L004acacb
L004aca1a:
  _asm cmp dword ptr [ebp - 0x1dc], 8
  _asm jg L004aca59
  _asm je L004ac8aa
  _asm cmp dword ptr [ebp - 0x1dc], 1
  _asm je L004ac5d6
  _asm cmp dword ptr [ebp - 0x1dc], 2
  _asm je L004ac783
  _asm cmp dword ptr [ebp - 0x1dc], 4
  _asm je L004ac5d6
  _asm jmp L004acacb
L004aca59:
  _asm cmp dword ptr [ebp - 0x1dc], 0x20
  _asm jg L004aca7e
  _asm je L004ac9f5
  _asm cmp dword ptr [ebp - 0x1dc], 0x10
  _asm je L004ac9f5
  _asm jmp L004acacb
L004aca7e:
  _asm cmp dword ptr [ebp - 0x1dc], 0x80
  _asm jg L004acaa6
  _asm je L004ac5d6
  _asm cmp dword ptr [ebp - 0x1dc], 0x40
  _asm je L004ac783
  _asm jmp L004acacb
L004acaa6:
  _asm cmp dword ptr [ebp - 0x1dc], 0x100
  _asm je L004ac783
  _asm cmp dword ptr [ebp - 0x1dc], 0x200
  _asm je L004ac9f5
  _asm jmp L004acacb
L004acacb:
  _asm mov eax, dword ptr DAT_006e8ee8
  _asm push eax
  _asm call _chdrive
  _asm add esp, 4
  _asm push 0x6dd3f0
  _asm call _chdir
  _asm add esp, 4
  _asm cmp dword ptr [ebp + 8], 8
  _asm jne L004acaf5
  _asm call FUN_0040d760
L004acaf5:
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm jne L004acc00
  _asm cmp dword ptr [ebp + 8], 8
  _asm jne L004acc00
  _asm cmp dword ptr [ebp - 4], 0
  _asm je L004acc00
  _asm call FUN_004f4b30
  _asm push 0x7f00
  _asm call FUN_00509e50
  _asm add esp, 4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm test eax, eax
  _asm je L004acb3c
  _asm call FUN_004a8720
L004acb3c:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004acb70
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004acb70
  _asm push 1
  _asm push 0x66dc37
  _asm push 0
  _asm push 0xfe
  _asm push 0
  _asm push 0x76
  _asm call FUN_00506c40
  _asm add esp, 0x18
L004acb70:
  _asm call FUN_004accc0
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004acbb2
  _asm cmp dword ptr DAT_0057b2ee, 2
  _asm jne L004acbb2
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm test eax, eax
  _asm je L004acbb2
  _asm movsx eax, word ptr DAT_0067d9d6
  _asm test eax, eax
  _asm je L004acbb2
  _asm call FUN_00487760
L004acbb2:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm jne L004acc00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b86
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1d0], 0x6dace0
  _asm push 0
  _asm push 0x715030
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004acc00:
  _asm cmp dword ptr [ebp + 8], 1
  _asm je L004acc2b
  _asm cmp dword ptr [ebp + 8], 4
  _asm je L004acc2b
  _asm cmp dword ptr [ebp + 8], 0x80
  _asm je L004acc2b
  _asm cmp dword ptr [ebp + 8], 0
  _asm jne L004acc81
L004acc2b:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004acc7c
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004acc7c
  _asm cmp dword ptr DAT_0057b2ee, 2
  _asm jne L004acc7c
  _asm cmp dword ptr [ebp - 0xd8], 0
  _asm jne L004acc7c
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004acc7c
  _asm push 0
  _asm push 0
  _asm push 1
  _asm push 0xfe
  _asm call FUN_0050a340
  _asm add esp, 0x10
L004acc7c:
  _asm call FUN_004078d0
L004acc81:
  _asm mov dword ptr DAT_0071b630, 0
  _asm mov eax, dword ptr DAT_0061b264
  _asm push eax
  _asm call _chdrive
  _asm add esp, 4
  _asm push 0x6dd3f0
  _asm call _chdir
  _asm add esp, 4
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm jmp L004accb1
L004accb1:
  ;
}
