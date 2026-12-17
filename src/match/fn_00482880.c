// MATCH: exact
// Oracle function at virtual address 0x00482880. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00645d00;
extern int DAT_00661100;
extern int DAT_0066d1ac;
extern int DAT_0066d24e;
extern int DAT_0066d266;
extern int DAT_0066d3b2;
extern int DAT_0066d40a;
extern int DAT_0066dc37;
extern int DAT_0066e508;
extern int DAT_00695f00;
extern int DAT_006dd4f8;
extern int DAT_006e8ef0;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00407d40();
int FUN_00407de0();
int FUN_004087b0();
int FUN_004091c0();
int FUN_004097f0();
int FUN_0044d6a0();
int FUN_0044eb90();
int FUN_0044ff50();
int FUN_00451620();
int FUN_00476150();
int FUN_0049d850();
int FUN_0051ef20();
int FUN_00520f60();
int FUN_00527180();
int sprintf();

int FUN_00482880()
{
  unsigned char local_pad[224];

  _asm mov dword ptr [ebp - 0xe0], 0
  _asm movsx eax, word ptr DAT_00645d00
  _asm test eax, eax
  _asm jl L004828c7
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm call FUN_0051ef20
  _asm add esp, 4
  _asm test eax, eax
  _asm je L004828c7
  _asm mov dword ptr [ebp - 0xe0], 1
L004828c7:
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm je L004828f6
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xb
  _asm jne L004828f6
  _asm cmp dword ptr DAT_00695f00, 0x481250
  _asm je L004828fb
L004828f6:
  _asm jmp L00483723
L004828fb:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm test byte ptr [ebp + 8], 2
  _asm je L00482ba9
  _asm push 6
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L00482ba9
  _asm movsx eax, word ptr DAT_00645d00
  _asm cmp eax, -1
  _asm je L00482ba9
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, 7
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm push 0x10
  _asm push 0x91
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm add eax, 4
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x718840
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 0x10
  _asm je L00482b82
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L00482abc
  _asm push 0
  _asm push 0xe0
  _asm push 0xe0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 0xd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm sub eax, 0xc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm sub eax, 0x16
  _asm push eax
  _asm call FUN_00407de0
  _asm add esp, 0x1c
  _asm jmp L00482b82
L00482abc:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L00482b3a
  _asm push 0
  _asm push 0xdc
  _asm push 0xdc
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 0xd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm sub eax, 0xc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm sub eax, 0x16
  _asm push eax
  _asm call FUN_00407de0
  _asm add esp, 0x1c
  _asm jmp L00482b82
L00482b3a:
  _asm push 0
  _asm push 0xb
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 0xd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm sub eax, 0xc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm sub eax, 0x16
  _asm push eax
  _asm call FUN_00407de0
  _asm add esp, 0x1c
L00482b82:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L00482ba9
  _asm push 0x13
  _asm push 0xb1
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00482ba9:
  _asm test byte ptr [ebp + 8], 1
  _asm je L00482d43
  _asm push 0x26
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L00482d43
  _asm movsx eax, word ptr DAT_00645d00
  _asm cmp eax, -1
  _asm je L00482d43
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm sub eax, 4
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm push 0x1c
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm je L00482d1c
  _asm push 0x680420
  _asm push 0x15
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 4
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6e]
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm shl ecx, 6
  _asm add eax, dword ptr [ecx + 0x692f74]
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0x680420
  _asm push 0x15
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 4
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x70]
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm inc ecx
  _asm shl ecx, 6
  _asm add eax, dword ptr [ecx + 0x692f74]
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0x680420
  _asm push 0x15
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 4
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x72]
  _asm mov ecx, dword ptr [ebp - 0xdc]
  _asm add ecx, 2
  _asm shl ecx, 6
  _asm add eax, dword ptr [ecx + 0x692f74]
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
L00482d1c:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L00482d43
  _asm push 0x1c
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00482d43:
  _asm test byte ptr [ebp + 8], 0x20
  _asm je L00482e11
  _asm push 7
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L00482e11
  _asm push 0x1a
  _asm push 0x3a
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm push 0x680420
  _asm push 0x15
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00661100
  _asm add eax, ecx
  _asm sub eax, 5
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L00482e11
  _asm push 0x1a
  _asm push 0x3a
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00482e11:
  _asm test byte ptr [ebp + 8], 0x80
  _asm je L00482f1d
  _asm push 0x37
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L00482f1d
  _asm mov dword ptr [ebp - 0xd0], 0x1a6
  _asm mov dword ptr [ebp - 0xd8], 0x195
  _asm mov dword ptr [ebp - 0xd4], 0
  _asm jmp L00482e61
L00482e5b:
  _asm inc dword ptr [ebp - 0xd4]
L00482e61:
  _asm cmp dword ptr [ebp - 0xd4], 4
  _asm jge L00482ef6
  _asm movsx eax, word ptr DAT_00645d00
  _asm cmp eax, -1
  _asm je L00482ebe
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, dword ptr [ebp - 0xd4]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x5e]
  _asm and eax, 0xff
  _asm cmp eax, 0xff
  _asm je L00482ebe
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm jne L00482eda
L00482ebe:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm add eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm call FUN_00451620
  _asm add esp, 8
  _asm jmp L00482ef1
L00482eda:
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm add eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm call FUN_0044eb90
  _asm add esp, 8
L00482ef1:
  _asm jmp L00482e5b
L00482ef6:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L00482f1d
  _asm push 0x14
  _asm push 0xa0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00482f1d:
  _asm test byte ptr [ebp + 8], 4
  _asm je L004830d5
  _asm push 0x26
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L004830d5
  _asm movsx eax, word ptr DAT_00645d00
  _asm cmp eax, -1
  _asm je L004830d5
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm sub eax, 0x16
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1e]
  _asm cmp eax, 1
  _asm jg L00482fad
  _asm mov eax, 1
L00482fad:
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xcc]
  _asm cmp eax, ecx
  _asm jl L00482fe5
  _asm mov eax, ecx
L00482fe5:
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1e]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x718844
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0x11
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm je L004830b1
  _asm push 0x1c
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x11
  _asm push 0x1c
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm add eax, 0x19
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 3
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0xd0]
  _asm add ebx, 0x35
  _asm push 0
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004830b1:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L004830d5
  _asm push 0x1e
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L004830d5:
  _asm test byte ptr [ebp + 8], 0x10
  _asm je L004832d6
  _asm push 0x27
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L004832d6
  _asm movsx eax, word ptr DAT_00645d00
  _asm cmp eax, -1
  _asm je L004832d6
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm sub eax, 0x16
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, byte ptr [ecx + edx + 0x7f]
  _asm cmp eax, ecx
  _asm jle L004831b7
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x7f]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x7e], al
L004831b7:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 0x64
  _asm jl L004831e3
  _asm mov eax, 0x64
L004831e3:
  _asm test eax, eax
  _asm jg L004831ed
  _asm xor eax, eax
L004831ed:
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm push 0x11
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm je L004832b2
  _asm push 0x1c
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7f]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x11
  _asm push 0x1f
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm add eax, 0x16
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x71884c
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 3
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0xd0]
  _asm add ebx, 0x35
  _asm push 0
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004832b2:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L004832d6
  _asm push 0x1e
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L004832d6:
  _asm test byte ptr [ebp + 8], 8
  _asm je L0048346b
  _asm push 0x28
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L0048346b
  _asm movsx eax, word ptr DAT_00645d00
  _asm cmp eax, -1
  _asm je L0048346b
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm sub eax, 0x16
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x511]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm add eax, ecx
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x519]
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm cmp eax, 0x64
  _asm jl L0048339f
  _asm mov eax, 0x64
L0048339f:
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x718850
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0x11
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm je L00483447
  _asm push 0x1c
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x11
  _asm push 0x21
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm add eax, 0x14
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 3
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0xd0]
  _asm add ebx, 0x35
  _asm push 0
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00483447:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0048346b
  _asm push 0x1e
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0048346b:
  _asm test byte ptr [ebp + 8], 0x40
  _asm je L004836fd
  _asm mov dword ptr [ebp - 0xd8], 0x192
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm push 2
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm push 0x651b80
  _asm push 0x1c
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm push 0
  _asm mov eax, 0x27
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066d3b2
  _asm sub eax, ecx
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm movsx eax, word ptr DAT_00645d00
  _asm test eax, eax
  _asm jl L004836de
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8e
  _asm je L0048351f
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm jne L0048353f
L0048351f:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 6
  _asm push eax
  _asm push 8
  _asm push 0x718858
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004836de
L0048353f:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 4
  _asm jl L0048355f
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L0048357f
L0048355f:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 6
  _asm push eax
  _asm push 8
  _asm push 0x71885c
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004836de
L0048357f:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L004835c8
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 6
  _asm push eax
  _asm push 8
  _asm push 0x718860
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004836de
L004835c8:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L00483643
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm je L00483643
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x86
  _asm jne L00483663
L00483643:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 6
  _asm push eax
  _asm push 8
  _asm push 0x718864
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004836de
L00483663:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm movsx ecx, word ptr DAT_0066d24e
  _asm add eax, ecx
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm cmp dword ptr [ebp - 0xd4], 9
  _asm jge L004836c0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 6
  _asm push eax
  _asm push 8
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm jmp L004836de
L004836c0:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 6
  _asm push eax
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
L004836de:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L004836fd
  _asm push 0x20
  _asm push 0x20
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm push 0
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L004836fd:
  _asm test byte ptr [ebp + 9], 2
  _asm je L00483723
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm movsx eax, word ptr DAT_0066d1ac
  _asm push eax
  _asm movsx eax, word ptr DAT_0066d266
  _asm push eax
  _asm call FUN_00520f60
  _asm add esp, 0xc
L00483723:
  ;
}
