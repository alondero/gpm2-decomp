// MATCH: exact
// Oracle function at virtual address 0x0051e7c0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0054e130;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern int DAT_00645d00;
extern int DAT_00645d02;
extern int DAT_0067d9d6;
extern int DAT_0067db2b;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_007208a0;
int FUN_00406770();
int FUN_00406830();
int FUN_00406e20();
int FUN_0044d760();
int FUN_00472f60();
int FUN_00482840();
int FUN_004875a0();
int FUN_004875c0();
int FUN_00487760();
int FUN_004b4010();
int FUN_004f50e0();
int FUN_00511840();
int FUN_00511b00();
int FUN_00523390();
int FUN_005270a0();
int FUN_0052c5d0();
int FUN_00532960();
int rand();

int FUN_0051e7c0()
{
  unsigned char local_pad[28];

  _asm mov eax, dword ptr DAT_00715090
  _asm mov dword ptr [ebp - 4], eax
  _asm push 0
  _asm call FUN_004f50e0
  _asm add esp, 4
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov dword ptr [ebp - 0x14], eax
  _asm jmp L0051ed43
L0051e7e6:
  _asm push 0
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm call FUN_005270a0
  _asm call FUN_00523390
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x16]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr DAT_0054e130
  _asm je L0051eab7
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x16]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x18], eax
  _asm jmp L0051ea94
L0051e852:
  _asm push 2
  _asm push 0
  _asm call FUN_00511840
  _asm add esp, 8
  _asm push 2
  _asm push 1
  _asm call FUN_00511840
  _asm add esp, 8
  _asm push 2
  _asm push 2
  _asm call FUN_00511840
  _asm add esp, 8
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0051e8dd
  _asm push 0
  _asm push 0
  _asm push 0
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb20]
  _asm push eax
  _asm push 6
  _asm push 0
  _asm push 0x3d
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0051e8dd:
  _asm jmp L0051eab7
L0051e8e2:
  _asm push 0x17
  _asm push 0
  _asm call FUN_00511840
  _asm add esp, 8
  _asm push 0x17
  _asm push 1
  _asm call FUN_00511840
  _asm add esp, 8
  _asm push 0x17
  _asm push 2
  _asm call FUN_00511840
  _asm add esp, 8
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0051e96d
  _asm push 0
  _asm push 0
  _asm push 0
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb20]
  _asm push eax
  _asm push 9
  _asm push 0
  _asm push 0x3d
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0051e96d:
  _asm jmp L0051eab7
L0051e972:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb34]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x22]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm movsx ecx, byte ptr [ecx + 0x6adb2c]
  _asm cmp eax, ecx
  _asm jl L0051e9e4
  _asm mov eax, ecx
L0051e9e4:
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm lea eax, [eax + eax*2]
  _asm mov dword ptr [ebp - 8], eax
  _asm add dword ptr [ebp - 8], 0x17
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 0
  _asm call FUN_00511840
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 1
  _asm call FUN_00511840
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 2
  _asm call FUN_00511840
  _asm add esp, 8
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L0051ea85
  _asm push 0
  _asm push 0
  _asm push 0
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb20]
  _asm push eax
  _asm push 9
  _asm push 0
  _asm push 0x3d
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L0051ea85:
  _asm jmp L0051eab7
  _asm jmp L0051eab7
  _asm jmp L0051eab7
L0051ea94:
  _asm cmp dword ptr [ebp - 0x18], 5
  _asm je L0051e852
  _asm cmp dword ptr [ebp - 0x18], 7
  _asm je L0051e972
  _asm cmp dword ptr [ebp - 0x18], 8
  _asm je L0051e8e2
  _asm jmp L0051eab7
L0051eab7:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0051eb0a
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L0051eb0a
  _asm push 0
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x16]
  _asm and eax, 0xff
  _asm push eax
  _asm push 4
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm push 0
  _asm call FUN_00532960
  _asm add esp, 0x14
L0051eb0a:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 5
  _asm je L0051ebb7
  _asm movsx eax, byte ptr DAT_0067db2b
  _asm cmp eax, 1
  _asm jne L0051eb2f
  _asm call FUN_004875a0
L0051eb2f:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x16]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm jmp L0051eb94
L0051eb59:
  _asm movsx eax, word ptr DAT_0067d9d6
  _asm test eax, eax
  _asm je L0051eb7e
  _asm push 1
  _asm push 1
  _asm call FUN_0052c5d0
  _asm add esp, 8
  _asm call FUN_004875c0
  _asm jmp L0051eb8a
L0051eb7e:
  _asm push 1
  _asm push 1
  _asm call FUN_00482840
  _asm add esp, 8
L0051eb8a:
  _asm jmp L0051ebb7
  _asm jmp L0051ebb7
L0051eb94:
  _asm cmp dword ptr [ebp - 0x1c], 5
  _asm je L0051eb59
  _asm cmp dword ptr [ebp - 0x1c], 7
  _asm jl L0051ebb7
  _asm cmp dword ptr [ebp - 0x1c], 8
  _asm jle L0051eb59
  _asm jmp L0051ebb7
L0051ebb7:
  _asm jmp L0051ed66
L0051ebbc:
  _asm push 1
  _asm mov eax, dword ptr DAT_00715090
  _asm push eax
  _asm call FUN_00472f60
  _asm add esp, 8
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x74]
  _asm xor eax, 0x200
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x74], ax
  _asm push 0
  _asm mov eax, dword ptr DAT_00715090
  _asm push eax
  _asm call FUN_00406830
  _asm add esp, 8
  _asm jmp L0051ed66
L0051ec22:
  _asm call FUN_00487760
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1bfb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2304
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10], 0x6dace0
  _asm push 0x34
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 6
  _asm jne L0051ed05
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 2
  _asm push 7
  _asm call FUN_00511b00
  _asm add esp, 4
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L0051ed05
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L0051ed05
  _asm push 0
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x78]
  _asm push eax
  _asm push 5
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm push 0
  _asm call FUN_00532960
  _asm add esp, 0x14
L0051ed05:
  _asm jmp L0051ed66
L0051ed0a:
  _asm mov eax, dword ptr DAT_00715090
  _asm sub eax, 2
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x16], al
  _asm push 0
  _asm call FUN_00406770
  _asm add esp, 4
  _asm jmp L0051ed66
  _asm jmp L0051ed66
L0051ed43:
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm je L0051e7e6
  _asm cmp dword ptr [ebp - 0x14], 1
  _asm je L0051ebbc
  _asm cmp dword ptr [ebp - 0x14], 0xb
  _asm je L0051ec22
  _asm jmp L0051ed0a
L0051ed66:
  ;
}
