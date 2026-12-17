// MATCH: exact
// Oracle function at virtual address 0x00479430. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0067dc20;
extern int DAT_0067dc21;
extern int DAT_0067dc22;
extern int DAT_0067dc23;
extern int DAT_0067dc24;
extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715078;
extern int DAT_007208a0;
int FUN_0044d760();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004508b0();
int FUN_0047e350();
int FUN_004e06a0();

int FUN_00479430()
{
  unsigned char local_pad[56];

  _asm mov dword ptr [ebp - 0x14], 0
  _asm mov dword ptr [ebp - 0xc], 0
  _asm cmp dword ptr [ebp + 8], 0
  _asm jne L004794b2
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x18bb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1c], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b15
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x20], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L00479844
L004794b2:
  _asm mov byte ptr DAT_0067dc24, 0
  _asm mov al, byte ptr DAT_0067dc24
  _asm mov byte ptr DAT_0067dc23, al
  _asm mov al, byte ptr DAT_0067dc23
  _asm mov byte ptr DAT_0067dc22, al
  _asm mov al, byte ptr DAT_0067dc22
  _asm mov byte ptr DAT_0067dc21, al
  _asm mov al, byte ptr DAT_0067dc21
  _asm mov byte ptr DAT_0067dc20, al
  _asm jmp L004794e9
L004794e6:
  _asm inc dword ptr [ebp - 0x14]
L004794e9:
  _asm cmp dword ptr [ebp - 0x14], 0x1a
  _asm jge L004795c9
  _asm push 0x10
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_0047e350
  _asm add esp, 0xc
  _asm cmp eax, 1
  _asm jne L004795c4
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov eax, dword ptr [eax + ecx + 0x6b2e42]
  _asm mov dword ptr [ebp - 0x18], eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov eax, dword ptr [eax + ecx + 0x6b2e46]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm add eax, eax
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jb L00479558
  _asm mov byte ptr DAT_0067dc20, 1
  _asm mov dword ptr [ebp - 0x14], 0x1a
L00479558:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm lea eax, [eax + eax*4]
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jb L0047956e
  _asm mov byte ptr DAT_0067dc21, 1
L0047956e:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0xf
  _asm sub edx, edx
  _asm div ecx
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jb L00479593
  _asm mov byte ptr DAT_0067dc22, 1
L00479593:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jb L004795ab
  _asm mov byte ptr DAT_0067dc23, 1
L004795ab:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jb L004795c4
  _asm mov byte ptr DAT_0067dc24, 1
L004795c4:
  _asm jmp L004794e6
L004795c9:
  _asm mov dword ptr DAT_0069c998, 0
  _asm push 0x479850
  _asm push 0x479e70
  _asm push 0x4799b0
  _asm call FUN_0044e0e0
  _asm add esp, 0xc
  _asm push 0
  _asm push 1
  _asm push 0
  _asm push 0x400d
  _asm push 0
  _asm push 0x199
  _asm push 0x23a
  _asm push 0x7184a8
  _asm push 0x63
  _asm call FUN_0044e240
  _asm add esp, 0x24
  _asm mov dword ptr [ebp - 0x14], 0
  _asm jmp L0047961f
L0047961c:
  _asm inc dword ptr [ebp - 0x14]
L0047961f:
  _asm cmp dword ptr [ebp - 0x14], 0x16
  _asm jae L004796ea
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov eax, dword ptr [eax*4 + 0x7180f0]
  _asm mov al, byte ptr [eax + 0x67dc20]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004796e5
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69ed20]
  _asm and eax, 0xff
  _asm cmp eax, 0xff
  _asm jne L004796e5
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov eax, dword ptr [eax*4 + 0x718040]
  _asm sar eax, 1
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm add eax, dword ptr [ecx*4 + 0x717f90]
  _asm sub eax, 0xa
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov eax, dword ptr [eax*4 + 0x718098]
  _asm sar eax, 1
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm add eax, dword ptr [ecx*4 + 0x717fe8]
  _asm sub eax, 0xa
  _asm mov dword ptr [ebp - 0x10], eax
  _asm push 0x8000
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, eax
  _asm add eax, 0x5d
  _asm push eax
  _asm push 0
  _asm push 0
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 0x7184ac
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 0x14
  _asm push eax
  _asm call FUN_0044e240
  _asm add esp, 0x24
  _asm inc dword ptr [ebp - 0xc]
L004796e5:
  _asm jmp L0047961c
L004796ea:
  _asm call FUN_004508b0
  _asm push 0
  _asm call FUN_0044ead0
  _asm add esp, 4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0067dc24
  _asm test eax, eax
  _asm jne L00479769
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ef1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x24], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fa9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x28], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L00479830
L00479769:
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm jne L004797d4
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ef1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2c], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2390
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x30], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L00479830
L004797d4:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ef1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x34], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1faa
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x38], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L00479830:
  _asm push 0x22
  _asm call FUN_004e06a0
  _asm add esp, 4
  _asm mov dword ptr DAT_00715078, 0
L00479844:
  ;
}
