// MATCH: exact
// Oracle function at virtual address 0x004a5360. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_0064604e;
extern int DAT_0066d264;
extern int DAT_0066e508;
extern int DAT_0069c994;
extern int DAT_0069eb24;
extern int DAT_006ac454;
extern int DAT_006be738;
extern int DAT_006dc704;
extern int DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_00716120;
extern int DAT_0071760c;
extern int DAT_00720880;
int FUN_0041de80();
int FUN_004417d0();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044e980();
int FUN_0044ead0();
int FUN_00450010();
int FUN_00480000();
int FUN_004a51a0();
int FUN_004a7600();
int FUN_004a7780();
int FUN_004a8310();
int FUN_00509e50();
int FUN_00530970();

int FUN_004a5360()
{
  unsigned char local_pad[100];

  _asm mov dword ptr [ebp - 0x5c], 0
  _asm mov dword ptr [ebp - 0x48], 0x31
  _asm mov dword ptr [ebp - 0x44], 0x71
  _asm mov dword ptr [ebp - 0x40], 0x32
  _asm mov dword ptr [ebp - 0x3c], 0x77
  _asm mov dword ptr [ebp - 0x38], 0x33
  _asm mov dword ptr [ebp - 0x34], 0x65
  _asm mov dword ptr [ebp - 0x30], 0x34
  _asm mov dword ptr [ebp - 0x2c], 0x72
  _asm mov dword ptr [ebp - 0x28], 0x35
  _asm mov dword ptr [ebp - 0x24], 0x74
  _asm mov dword ptr [ebp - 0x20], 0x36
  _asm mov dword ptr [ebp - 0x1c], 0x79
  _asm mov dword ptr [ebp - 0x18], 0x37
  _asm mov dword ptr [ebp - 0x14], 0x75
  _asm mov dword ptr [ebp - 0x10], 0x38
  _asm mov dword ptr [ebp - 0xc], 0x69
  _asm mov dword ptr [ebp - 8], 0x39
  _asm mov dword ptr [ebp - 4], 0x6f
  _asm cmp dword ptr DAT_0057b2ee, 2
  _asm jne L004a541d
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L004a541d
  _asm push 0
  _asm push 0xfa0
  _asm push 0x1e
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call dword ptr DAT_00720880
L004a541d:
  _asm mov dword ptr DAT_0069c994, 0
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a5445
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov dword ptr DAT_0069c994, eax
  _asm jmp L004a544a
L004a5445:
  _asm call FUN_004a7780
L004a544a:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a5492
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L004a5492
  _asm push 0x7f02
  _asm call FUN_00509e50
  _asm add esp, 4
  _asm push 8
  _asm call FUN_00480000
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_006be738
  _asm mov dword ptr DAT_006dc704, eax
  _asm push 0x7f00
  _asm call FUN_00509e50
  _asm add esp, 4
L004a5492:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm jne L004a54b8
  _asm movsx eax, word ptr DAT_00716120
  _asm cmp eax, 0x7cc
  _asm jne L004a54b8
  _asm call FUN_004a51a0
L004a54b8:
  _asm jmp L004a54c0
L004a54bd:
  _asm inc dword ptr [ebp - 0x5c]
L004a54c0:
  _asm cmp dword ptr [ebp - 0x5c], 0xd
  _asm jge L004a59fa
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x6514e0]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_0041de80
  _asm add esp, 8
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515bc], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515bc]
  _asm cmp eax, dword ptr [ebp - 0x60]
  _asm jge L004a553f
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515bc]
  _asm mov dword ptr [ebp - 0x60], eax
L004a553f:
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515b0], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x6514e2]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_0041de80
  _asm add esp, 8
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515be], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515be]
  _asm cmp eax, dword ptr [ebp - 0x60]
  _asm jge L004a55ce
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515be]
  _asm mov dword ptr [ebp - 0x60], eax
L004a55ce:
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515b2], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x6514e4]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_0041de80
  _asm add esp, 8
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515c0], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515c0]
  _asm cmp eax, dword ptr [ebp - 0x60]
  _asm jge L004a565d
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515c0]
  _asm mov dword ptr [ebp - 0x60], eax
L004a565d:
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515b4], ax
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm mov dword ptr [ebp - 0x64], 0
  _asm jmp L004a568d
L004a568a:
  _asm inc dword ptr [ebp - 0x64]
L004a568d:
  _asm cmp dword ptr [ebp - 0x64], 3
  _asm jge L004a56c5
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x64]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm cmp eax, -1
  _asm je L004a56c0
  _asm inc dword ptr [ebp - 0x4c]
L004a56c0:
  _asm jmp L004a568a
L004a56c5:
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x6514e6]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004a570e
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov word ptr [eax + 0x6515c2], 3
  _asm jmp L004a5727
L004a570e:
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov word ptr [eax + 0x6515c2], 2
L004a5727:
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515c2]
  _asm cmp eax, dword ptr [ebp - 0x60]
  _asm jge L004a5761
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515c2]
  _asm mov dword ptr [ebp - 0x60], eax
L004a5761:
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515b6], ax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515c4], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x6514e8]
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm cmp eax, ecx
  _asm jl L004a57b4
  _asm mov eax, ecx
L004a57b4:
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515b8], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov word ptr [eax + 0x6515c6], 0x64
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x6514ea]
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6515ba], ax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x65160f], 0
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x651611], 0
  _asm mov dword ptr [ebp - 0x64], 0
  _asm jmp L004a584a
L004a5847:
  _asm inc dword ptr [ebp - 0x64]
L004a584a:
  _asm cmp dword ptr [ebp - 0x64], 0x1a
  _asm jge L004a58c4
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b2e34]
  _asm cmp eax, dword ptr [ebp - 0x5c]
  _asm jne L004a58bf
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x65160f]
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b2e32]
  _asm movsx ecx, word ptr DAT_006ac454
  _asm cmp eax, ecx
  _asm jne L004a58bf
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x651611], 1
L004a58bf:
  _asm jmp L004a5847
L004a58c4:
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax*2 + 0x6514ec]
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov byte ptr [ecx + 0x651610], al
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov word ptr [eax + 0x6515d4], 0
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb59]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm movsx ecx, word ptr DAT_006ac454
  _asm shl ecx, 2
  _asm mov eax, dword ptr [ecx + eax*4 + 0x7168d8]
  _asm mov dword ptr [ebp - 0x58], eax
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm add eax, eax
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, 0x64
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x14
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov dword ptr [ecx + 0x6515c8], eax
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, 0x64
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 3
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov dword ptr [ecx + 0x6515cc], eax
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm shl eax, 2
  _asm mov ecx, 0x64
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, 0x64
  _asm sub edx, edx
  _asm div ecx
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [edx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm sub ecx, edx
  _asm mov dword ptr [ecx + 0x6515d0], eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov dword ptr [eax*4 + 0x69f512], 0
  _asm jmp L004a54bd
L004a59fa:
  _asm mov dword ptr DAT_0069c994, 0xffffffff
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a5a5c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a1]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004a5a4d
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov dword ptr DAT_0069c994, eax
  _asm jmp L004a5a57
L004a5a4d:
  _asm call FUN_00530970
  _asm jmp L004a5cd5
L004a5a57:
  _asm jmp L004a5b21
L004a5a5c:
  _asm mov dword ptr [ebp - 0x64], 0
  _asm jmp L004a5a6b
L004a5a68:
  _asm inc dword ptr [ebp - 0x64]
L004a5a6b:
  _asm cmp dword ptr [ebp - 0x64], 0xd
  _asm jge L004a5b21
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a1]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004a5aba
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov word ptr [eax + 0x6515d4], 1
  _asm jmp L004a5b1c
L004a5aba:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004a5af6
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov dword ptr DAT_0069c994, eax
  _asm mov dword ptr [ebp - 0x64], 0xd
  _asm jmp L004a5b1c
L004a5af6:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm push eax
  _asm call FUN_004a7600
  _asm add esp, 4
  _asm mov ecx, dword ptr [ebp - 0x64]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f512], eax
L004a5b1c:
  _asm jmp L004a5a68
L004a5b21:
  _asm cmp dword ptr DAT_0069c994, -1
  _asm jne L004a5b42
  _asm call FUN_004a8310
  _asm push 4
  _asm call FUN_00480000
  _asm add esp, 4
  _asm jmp L004a5cd5
L004a5b42:
  _asm mov word ptr DAT_0066d264, 0
  _asm mov ax, word ptr DAT_0066e508
  _asm and eax, 0xffef
  _asm mov word ptr DAT_0066e508, ax
  _asm mov byte ptr DAT_0064604e, 0
  _asm push 0x407550
  _asm push 0x4a68a0
  _asm push 0x4a6590
  _asm call FUN_0044e0e0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0x64], 0
  _asm jmp L004a5b89
L004a5b86:
  _asm inc dword ptr [ebp - 0x64]
L004a5b89:
  _asm cmp dword ptr [ebp - 0x64], 7
  _asm jge L004a5c63
  _asm mov dword ptr [ebp - 0x50], 0x78
  _asm cmp dword ptr [ebp - 0x64], 4
  _asm jl L004a5bda
  _asm cmp dword ptr [ebp - 0x64], 6
  _asm jl L004a5bc4
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0xa0
  _asm mov dword ptr [ebp - 0x54], eax
  _asm jmp L004a5bd5
L004a5bc4:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x82
  _asm mov dword ptr [ebp - 0x54], eax
L004a5bd5:
  _asm jmp L004a5be9
L004a5bda:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x64
  _asm mov dword ptr [ebp - 0x54], eax
L004a5be9:
  _asm push 8
  _asm push 0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov eax, dword ptr [ebp + eax*8 - 0x48]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm sub eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm add eax, 0x82
  _asm push eax
  _asm push 0x718b28
  _asm push 0
  _asm call FUN_0044e240
  _asm add esp, 0x24
  _asm push 0x10
  _asm push 0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov eax, dword ptr [ebp + eax*8 - 0x44]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm sub eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm add eax, 0x6e
  _asm push eax
  _asm push 0x718b2c
  _asm push 0
  _asm call FUN_0044e240
  _asm add esp, 0x24
  _asm push 0x10
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm sub eax, 0xa
  _asm push eax
  _asm push 0
  _asm call FUN_0044e980
  _asm add esp, 0x14
  _asm jmp L004a5b86
L004a5c63:
  _asm push 0
  _asm push 7
  _asm push 1
  _asm push 0x400d
  _asm push 2
  _asm push 0x199
  _asm push 0x23a
  _asm push 0x718b30
  _asm push 0
  _asm call FUN_0044e240
  _asm add esp, 0x24
  _asm push 0
  _asm push 9
  _asm push 1
  _asm push 0x401b
  _asm push 2
  _asm push 0x199
  _asm push 0x1f4
  _asm push 0x718b34
  _asm push 0
  _asm call FUN_0044e240
  _asm add esp, 0x24
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a5ccb
  _asm mov eax, dword ptr DAT_0071760c
  _asm dec eax
  _asm push eax
  _asm call FUN_00450010
  _asm add esp, 4
L004a5ccb:
  _asm push 0
  _asm call FUN_0044ead0
  _asm add esp, 4
L004a5cd5:
  ;
}
