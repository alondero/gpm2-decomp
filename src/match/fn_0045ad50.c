// MATCH: exact
// Oracle function at virtual address 0x0045ad50. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00645d02;
extern int DAT_006909e0;
extern int DAT_00690a00;
extern int DAT_006973c0;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern int DAT_006b3d28;
extern int DAT_006e8ef0;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00715094;
extern int DAT_00717610;
int FUN_00406e20();
int FUN_0040d630();
int FUN_00453a20();
int FUN_00453b20();
int FUN_00454760();
int FUN_004548b0();
int FUN_00456290();
int FUN_00456dc0();
int FUN_0045a1d0();
int FUN_0045aa80();
int FUN_0045b1e0();
int FUN_0045bae0();
int FUN_00532960();
int FUN_005329d0();

int FUN_0045ad50()
{
  unsigned char local_pad[32];

  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L0045ad7f
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm jmp L0045ad90
L0045ad7f:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0xc], eax
L0045ad90:
  _asm mov eax, dword ptr DAT_00715090
  _asm mov dword ptr [ebp - 0x20], eax
  _asm jmp L0045b1ad
L0045ad9d:
  _asm mov eax, dword ptr DAT_006909e0
  _asm mov dword ptr [ebp - 0xc], eax
  _asm push 0
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 0xc]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xc], eax
  _asm cmp dword ptr [ebp - 0xc], 0x10
  _asm je L0045af89
  _asm mov eax, dword ptr DAT_0069c99c
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0xc]
  _asm lea eax, [eax + eax*2]
  _asm cmp dword ptr [eax*2 + 0x6b2250], 0
  _asm jl L0045af89
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045bae0
  _asm add esp, 0x14
  _asm test eax, eax
  _asm jne L0045ae35
  _asm jmp L0045af00
L0045ae35:
  _asm mov byte ptr DAT_006b3d28, 1
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0045aeb6
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L0045aeb6
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 5
  _asm jne L0045aeb6
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr DAT_0069c998
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm push 0
  _asm call FUN_00532960
  _asm add esp, 0x14
  _asm jmp L0045af00
L0045aeb6:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0045af00
  _asm movsx eax, word ptr DAT_00645d02
  _asm test eax, eax
  _asm jne L0045af00
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr DAT_0069c998
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm push 0xc9
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm push 0
  _asm call FUN_005329d0
  _asm add esp, 0x14
L0045af00:
  _asm cmp dword ptr DAT_0069c99c, 0xb
  _asm jl L0045af4a
  _asm call FUN_00453a20
  _asm push 1
  _asm mov eax, dword ptr DAT_0069c99c
  _asm sub eax, 0xb
  _asm push eax
  _asm call FUN_004548b0
  _asm add esp, 8
  _asm push 1
  _asm push 0x19b
  _asm push 0x191
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045a1d0
  _asm add esp, 0x14
  _asm jmp L0045af7f
L0045af4a:
  _asm call FUN_00453b20
  _asm push 1
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm call FUN_00454760
  _asm add esp, 8
  _asm push 1
  _asm push 0x19b
  _asm push 0x191
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045a1d0
  _asm add esp, 0x14
L0045af7f:
  _asm push 1
  _asm call FUN_0040d630
  _asm add esp, 4
L0045af89:
  _asm jmp L0045b1d0
L0045af8e:
  _asm push 0
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm jmp L0045b1d0
L0045af9d:
  _asm push 4
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm call FUN_00456290
  _asm add esp, 4
  _asm jmp L0045b1d0
L0045afba:
  _asm mov eax, dword ptr DAT_0069c99c
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0xc]
  _asm lea eax, [eax + eax*2]
  _asm cmp dword ptr [eax*2 + 0x6b2250], 0
  _asm jge L0045afdb
  _asm jmp L0045b1d0
L0045afdb:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L0045b010
  _asm cmp dword ptr DAT_00715094, 3
  _asm jne L0045b004
  _asm mov dword ptr [ebp - 0x14], 1
  _asm jmp L0045b00b
L0045b004:
  _asm mov dword ptr [ebp - 0x14], 0
L0045b00b:
  _asm jmp L0045b030
L0045b010:
  _asm cmp dword ptr DAT_006973c0, 3
  _asm jne L0045b029
  _asm mov dword ptr [ebp - 0x14], 1
  _asm jmp L0045b030
L0045b029:
  _asm mov dword ptr [ebp - 0x14], 0
L0045b030:
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm je L0045b04b
  _asm push 1
  _asm push 0
  _asm call FUN_0045b1e0
  _asm add esp, 8
  _asm jmp L0045b1a3
L0045b04b:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L0045b080
  _asm cmp dword ptr DAT_00715094, 1
  _asm jne L0045b074
  _asm mov dword ptr [ebp - 0x18], 1
  _asm jmp L0045b07b
L0045b074:
  _asm mov dword ptr [ebp - 0x18], 0
L0045b07b:
  _asm jmp L0045b0a0
L0045b080:
  _asm cmp dword ptr DAT_006973c0, 1
  _asm jne L0045b099
  _asm mov dword ptr [ebp - 0x18], 1
  _asm jmp L0045b0a0
L0045b099:
  _asm mov dword ptr [ebp - 0x18], 0
L0045b0a0:
  _asm cmp dword ptr [ebp - 0x18], 0
  _asm je L0045b0c0
  _asm push 1
  _asm mov eax, dword ptr DAT_00715090
  _asm dec eax
  _asm push eax
  _asm call FUN_0045b1e0
  _asm add esp, 8
  _asm jmp L0045b1a3
L0045b0c0:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L0045b0e0
  _asm mov eax, dword ptr DAT_0071508c
  _asm and eax, 1
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm jmp L0045b0eb
L0045b0e0:
  _asm mov eax, dword ptr DAT_00690a00
  _asm and eax, 1
  _asm mov dword ptr [ebp - 0x1c], eax
L0045b0eb:
  _asm cmp dword ptr [ebp - 0x1c], 0
  _asm je L0045b1a3
  _asm push 1
  _asm mov eax, dword ptr DAT_00715090
  _asm dec eax
  _asm push eax
  _asm call FUN_0045b1e0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 8], 0
  _asm jmp L0045b115
L0045b112:
  _asm inc dword ptr [ebp - 8]
L0045b115:
  _asm cmp dword ptr [ebp - 8], 0x10
  _asm jge L0045b162
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp - 8]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x69f16c]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0xc]
  _asm jne L0045b15d
  _asm jmp L0045b162
L0045b15d:
  _asm jmp L0045b112
L0045b162:
  _asm mov eax, dword ptr [ebp - 8]
  _asm cmp dword ptr DAT_006909e0, eax
  _asm je L0045b1a3
  _asm mov eax, dword ptr DAT_006909e0
  _asm mov dword ptr [ebp - 4], eax
  _asm mov dword ptr DAT_006909e0, 0xffffffff
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm call FUN_0045aa80
  _asm add esp, 4
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov dword ptr DAT_006909e0, eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call FUN_0045aa80
  _asm add esp, 4
L0045b1a3:
  _asm jmp L0045b1d0
  _asm jmp L0045b1d0
L0045b1ad:
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm je L0045ad9d
  _asm cmp dword ptr [ebp - 0x20], 1
  _asm je L0045af8e
  _asm cmp dword ptr [ebp - 0x20], 2
  _asm je L0045af9d
  _asm jmp L0045afba
L0045b1d0:
  ;
}
