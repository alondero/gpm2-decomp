// MATCH: exact
// Oracle function at virtual address 0x00450ad0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006909f8;
extern int DAT_00690a00;
extern int DAT_00692f64;
extern int DAT_00692f68;
extern int DAT_00695ef4;
extern int DAT_00695f0c;
extern int DAT_006973c0;
extern int DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7350;
extern int DAT_0071508c;
extern int DAT_00715094;
extern int DAT_00717610;
extern int DAT_00717614;
extern int DAT_0071761c;
extern int DAT_00717620;
extern int DAT_00720880;
int FUN_004091c0();
int FUN_0044d6a0();
int FUN_00451200();
int FUN_00451550();

int FUN_00450ad0()
{
  unsigned char local_pad[36];

  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f9c], 0xc8
  _asm jle L00451093
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00450b26
  _asm cmp dword ptr DAT_00715094, 4
  _asm jne L00450b1a
  _asm mov dword ptr [ebp - 0xc], 1
  _asm jmp L00450b21
L00450b1a:
  _asm mov dword ptr [ebp - 0xc], 0
L00450b21:
  _asm jmp L00450b46
L00450b26:
  _asm cmp dword ptr DAT_006973c0, 4
  _asm jne L00450b3f
  _asm mov dword ptr [ebp - 0xc], 1
  _asm jmp L00450b46
L00450b3f:
  _asm mov dword ptr [ebp - 0xc], 0
L00450b46:
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L00450c9d
  _asm mov eax, dword ptr DAT_00695f0c
  _asm cmp dword ptr DAT_00695ef4, eax
  _asm jne L00450b7a
  _asm cmp dword ptr DAT_00695ef4, -1
  _asm je L00450b7a
  _asm mov dword ptr [ebp - 4], 1
  _asm jmp L00450b81
L00450b7a:
  _asm mov dword ptr [ebp - 4], 0
L00450b81:
  _asm call FUN_00451550
  _asm cmp dword ptr DAT_00695ef4, -1
  _asm je L00450bfc
  _asm mov eax, dword ptr DAT_006f7350
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f90]
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00450bfc:
  _asm cmp dword ptr [ebp - 4], 0
  _asm je L00450c93
  _asm mov eax, dword ptr DAT_00695ef4
  _asm inc eax
  _asm mov dword ptr DAT_006909f8, eax
  _asm cmp dword ptr DAT_006909f8, 0
  _asm jl L00450c7f
  _asm cmp dword ptr DAT_006909f8, 0x30
  _asm jg L00450c7f
  _asm cmp dword ptr DAT_006909f8, 0x2a
  _asm jne L00450c5d
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0071761c
  _asm mov dword ptr DAT_006909f8, eax
  _asm mov al, byte ptr DAT_00717620
  _asm mov byte ptr DAT_0071761c, al
  _asm mov al, byte ptr DAT_006909f8
  _asm mov byte ptr DAT_00717620, al
  _asm jmp L00450c71
L00450c5d:
  _asm mov al, byte ptr DAT_00717620
  _asm mov byte ptr DAT_0071761c, al
  _asm mov al, byte ptr DAT_006909f8
  _asm mov byte ptr DAT_00717620, al
L00450c71:
  _asm mov eax, dword ptr DAT_006909f8
  _asm push eax
  _asm call FUN_00451200
  _asm add esp, 4
L00450c7f:
  _asm mov dword ptr DAT_00695ef4, 0xffffffff
  _asm jmp L0045112c
  _asm jmp L00450c9d
L00450c93:
  _asm mov dword ptr DAT_00695ef4, 0xffffffff
L00450c9d:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00450cd2
  _asm cmp dword ptr DAT_00715094, 1
  _asm jne L00450cc6
  _asm mov dword ptr [ebp - 0x10], 1
  _asm jmp L00450ccd
L00450cc6:
  _asm mov dword ptr [ebp - 0x10], 0
L00450ccd:
  _asm jmp L00450cf2
L00450cd2:
  _asm cmp dword ptr DAT_006973c0, 1
  _asm jne L00450ceb
  _asm mov dword ptr [ebp - 0x10], 1
  _asm jmp L00450cf2
L00450ceb:
  _asm mov dword ptr [ebp - 0x10], 0
L00450cf2:
  _asm cmp dword ptr [ebp - 0x10], 0
  _asm je L00450d6e
  _asm mov eax, dword ptr DAT_00717610
  _asm mov dword ptr [ebp - 8], eax
  _asm call FUN_00451550
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov dword ptr DAT_00717610, eax
  _asm push 0
  _asm push 0x1f4
  _asm push 0xc
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call dword ptr DAT_00720880
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm sub eax, 0xc9
  _asm mov dword ptr DAT_00695f0c, eax
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr DAT_00692f64, eax
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm mov dword ptr DAT_00692f68, eax
  _asm mov dword ptr DAT_00717614, 1
L00450d6e:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00450da3
  _asm cmp dword ptr DAT_00715094, 5
  _asm jne L00450d97
  _asm mov dword ptr [ebp - 0x14], 1
  _asm jmp L00450d9e
L00450d97:
  _asm mov dword ptr [ebp - 0x14], 0
L00450d9e:
  _asm jmp L00450dc3
L00450da3:
  _asm cmp dword ptr DAT_006973c0, 5
  _asm jne L00450dbc
  _asm mov dword ptr [ebp - 0x14], 1
  _asm jmp L00450dc3
L00450dbc:
  _asm mov dword ptr [ebp - 0x14], 0
L00450dc3:
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm je L00450e29
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm sub eax, 0xc9
  _asm mov dword ptr DAT_00695ef4, eax
  _asm mov eax, dword ptr DAT_00695ef4
  _asm mov dword ptr DAT_00695f0c, eax
  _asm mov eax, dword ptr DAT_00717610
  _asm mov dword ptr DAT_006909f8, eax
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr DAT_00692f64, eax
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm mov dword ptr DAT_00692f68, eax
  _asm mov dword ptr DAT_00717614, 1
L00450e29:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00450e49
  _asm mov eax, dword ptr DAT_0071508c
  _asm and eax, 4
  _asm mov dword ptr [ebp - 0x18], eax
  _asm jmp L00450e54
L00450e49:
  _asm mov eax, dword ptr DAT_00690a00
  _asm and eax, 4
  _asm mov dword ptr [ebp - 0x18], eax
L00450e54:
  _asm cmp dword ptr [ebp - 0x18], 0
  _asm jne L00450ebd
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00450e93
  _asm cmp dword ptr DAT_00715094, 5
  _asm jne L00450e87
  _asm mov dword ptr [ebp - 0x1c], 1
  _asm jmp L00450e8e
L00450e87:
  _asm mov dword ptr [ebp - 0x1c], 0
L00450e8e:
  _asm jmp L00450eb3
L00450e93:
  _asm cmp dword ptr DAT_006973c0, 5
  _asm jne L00450eac
  _asm mov dword ptr [ebp - 0x1c], 1
  _asm jmp L00450eb3
L00450eac:
  _asm mov dword ptr [ebp - 0x1c], 0
L00450eb3:
  _asm cmp dword ptr [ebp - 0x1c], 0
  _asm je L00450fa3
L00450ebd:
  _asm cmp dword ptr DAT_00695ef4, -1
  _asm je L00450fa3
  _asm mov eax, dword ptr DAT_00695f0c
  _asm cmp dword ptr DAT_00695ef4, eax
  _asm jne L00450fa3
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00450f10
  _asm cmp dword ptr DAT_00715094, 3
  _asm jne L00450f04
  _asm mov dword ptr [ebp - 0x20], 1
  _asm jmp L00450f0b
L00450f04:
  _asm mov dword ptr [ebp - 0x20], 0
L00450f0b:
  _asm jmp L00450f30
L00450f10:
  _asm cmp dword ptr DAT_006973c0, 3
  _asm jne L00450f29
  _asm mov dword ptr [ebp - 0x20], 1
  _asm jmp L00450f30
L00450f29:
  _asm mov dword ptr [ebp - 0x20], 0
L00450f30:
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm jne L00450fa3
  _asm mov eax, dword ptr DAT_006f7350
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f94]
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00450fa3:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00450fd8
  _asm cmp dword ptr DAT_00715094, 3
  _asm jne L00450fcc
  _asm mov dword ptr [ebp - 0x24], 1
  _asm jmp L00450fd3
L00450fcc:
  _asm mov dword ptr [ebp - 0x24], 0
L00450fd3:
  _asm jmp L00450ff8
L00450fd8:
  _asm cmp dword ptr DAT_006973c0, 3
  _asm jne L00450ff1
  _asm mov dword ptr [ebp - 0x24], 1
  _asm jmp L00450ff8
L00450ff1:
  _asm mov dword ptr [ebp - 0x24], 0
L00450ff8:
  _asm cmp dword ptr [ebp - 0x24], 0
  _asm je L0045108e
  _asm call FUN_00451550
  _asm cmp dword ptr DAT_00695ef4, -1
  _asm je L0045108e
  _asm mov eax, dword ptr DAT_00695f0c
  _asm cmp dword ptr DAT_00695ef4, eax
  _asm jne L0045108e
  _asm mov eax, dword ptr DAT_006f7350
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f90]
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr DAT_006909f8
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0045108e:
  _asm jmp L0045112c
L00451093:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f9c], 0x64
  _asm jle L0045112c
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm sub eax, 0x64
  _asm mov dword ptr DAT_00717610, eax
  _asm cmp dword ptr DAT_00717610, 0
  _asm jl L0045112c
  _asm cmp dword ptr DAT_00717610, 0x30
  _asm jg L0045112c
  _asm cmp dword ptr DAT_00717610, 0x2a
  _asm jne L0045110a
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0071761c
  _asm mov dword ptr DAT_00717610, eax
  _asm mov al, byte ptr DAT_00717620
  _asm mov byte ptr DAT_0071761c, al
  _asm mov al, byte ptr DAT_00717610
  _asm mov byte ptr DAT_00717620, al
  _asm jmp L0045111e
L0045110a:
  _asm mov al, byte ptr DAT_00717620
  _asm mov byte ptr DAT_0071761c, al
  _asm mov al, byte ptr DAT_00717610
  _asm mov byte ptr DAT_00717620, al
L0045111e:
  _asm mov eax, dword ptr DAT_00717610
  _asm push eax
  _asm call FUN_00451200
  _asm add esp, 4
L0045112c:
  ;
}
