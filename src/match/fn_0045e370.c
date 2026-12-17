// MATCH: exact
// Oracle function at virtual address 0x0045e370. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00680410;
extern int DAT_00680f7c;
extern int DAT_00680f80;
extern int DAT_00681192;
extern int DAT_006907de;
extern int DAT_006909d9;
extern int DAT_006909dc;
extern int DAT_006909e4;
extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006dfb08;
int FUN_00405530();
int FUN_00407920();
int FUN_0044d6a0();
int FUN_0045e230();
int FUN_0049d850();
int rand();

int FUN_0045e370()
{
  unsigned char local_pad[52];

  _asm mov byte ptr [ebp - 8], 0
  _asm cmp dword ptr DAT_006909dc, 3
  _asm jne L0045e3e2
  _asm cmp dword ptr DAT_00680f80, 8
  _asm jle L0045e3a3
  _asm sub dword ptr DAT_00680f80, 8
  _asm jmp L0045e3ad
L0045e3a3:
  _asm mov dword ptr DAT_00680f80, 0
L0045e3ad:
  _asm cmp dword ptr DAT_00680f7c, 7
  _asm jle L0045e3c6
  _asm sub dword ptr DAT_00680f7c, 7
  _asm jmp L0045e3dd
L0045e3c6:
  _asm mov dword ptr DAT_00680f7c, 0
  _asm cmp dword ptr DAT_00680f80, 0
  _asm jne L0045e3dd
L0045e3dd:
  _asm jmp L0045e60b
L0045e3e2:
  _asm cmp dword ptr DAT_006909dc, 1
  _asm jne L0045e4c0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6907e0]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00680410
  _asm sub eax, ecx
  _asm cmp eax, dword ptr DAT_00680f80
  _asm jle L0045e42f
  _asm add dword ptr DAT_00680f80, 8
  _asm jmp L0045e433
L0045e42f:
  _asm mov byte ptr [ebp - 8], 1
L0045e433:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x680f90]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00680410
  _asm sub eax, ecx
  _asm cmp eax, dword ptr DAT_00680f7c
  _asm jle L0045e473
  _asm add dword ptr DAT_00680f7c, 7
  _asm jmp L0045e48b
L0045e473:
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 8]
  _asm cmp eax, 1
  _asm jne L0045e48b
  _asm mov dword ptr DAT_006909dc, 2
L0045e48b:
  _asm mov eax, dword ptr DAT_00680f80
  _asm cmp eax, 1
  _asm jg L0045e49e
  _asm mov eax, 1
L0045e49e:
  _asm mov dword ptr DAT_00680f80, eax
  _asm mov eax, dword ptr DAT_00680f7c
  _asm cmp eax, 1
  _asm jg L0045e4b6
  _asm mov eax, 1
L0045e4b6:
  _asm mov dword ptr DAT_00680f7c, eax
  _asm jmp L0045e60b
L0045e4c0:
  _asm cmp dword ptr DAT_006909dc, 2
  _asm jne L0045e60b
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L0045e554
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x680f90]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00680410
  _asm sub eax, ecx
  _asm cmp eax, dword ptr DAT_00680f7c
  _asm jle L0045e536
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr DAT_00680f7c, eax
  _asm jmp L0045e554
L0045e536:
  _asm xor ebx, ebx
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm sub ebx, eax
  _asm neg ebx
  _asm sub dword ptr DAT_00680f7c, ebx
L0045e554:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L0045e5db
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6907e0]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00680410
  _asm sub eax, ecx
  _asm cmp eax, dword ptr DAT_00680f80
  _asm jle L0045e5bd
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm add dword ptr DAT_00680f80, eax
  _asm jmp L0045e5db
L0045e5bd:
  _asm xor ebx, ebx
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm sub ebx, eax
  _asm neg ebx
  _asm sub dword ptr DAT_00680f80, ebx
L0045e5db:
  _asm mov eax, dword ptr DAT_00680f80
  _asm cmp eax, 1
  _asm jg L0045e5ee
  _asm mov eax, 1
L0045e5ee:
  _asm mov dword ptr DAT_00680f80, eax
  _asm mov eax, dword ptr DAT_00680f7c
  _asm cmp eax, 1
  _asm jg L0045e606
  _asm mov eax, 1
L0045e606:
  _asm mov dword ptr DAT_00680f7c, eax
L0045e60b:
  _asm mov dword ptr [ebp - 0x24], 0x3e7
  _asm mov dword ptr [ebp - 0x28], 0x3e7
  _asm mov dword ptr [ebp - 0x14], 0
  _asm mov dword ptr [ebp - 0x1c], 0
  _asm mov dword ptr [ebp - 0x20], 0
  _asm mov dword ptr [ebp - 0x30], 0
  _asm mov dword ptr DAT_006dfb08, 0xb
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_006909e4
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm jmp L0045e653
L0045e64f:
  _asm add dword ptr [ebp - 0x2c], 0x18
L0045e653:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_00681192
  _asm sub eax, 0x18
  _asm cmp eax, dword ptr [ebp - 0x2c]
  _asm jle L0045e7a1
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680600]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680602]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x18], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680620]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680622]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm cmp eax, ecx
  _asm jl L0045e6c3
  _asm mov eax, ecx
L0045e6c3:
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm cmp eax, ecx
  _asm jl L0045e6d0
  _asm mov eax, ecx
L0045e6d0:
  _asm mov dword ptr [ebp - 0x24], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm cmp eax, ecx
  _asm jl L0045e6e3
  _asm mov eax, ecx
L0045e6e3:
  _asm mov ecx, dword ptr [ebp - 0x28]
  _asm cmp eax, ecx
  _asm jl L0045e6f0
  _asm mov eax, ecx
L0045e6f0:
  _asm mov dword ptr [ebp - 0x28], eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm cmp eax, ecx
  _asm jg L0045e703
  _asm mov eax, ecx
L0045e703:
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm cmp eax, ecx
  _asm jg L0045e710
  _asm mov eax, ecx
L0045e710:
  _asm mov dword ptr [ebp - 0x20], eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm cmp eax, ecx
  _asm jg L0045e723
  _asm mov eax, ecx
L0045e723:
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm cmp eax, ecx
  _asm jg L0045e730
  _asm mov eax, ecx
L0045e730:
  _asm mov dword ptr [ebp - 0x30], eax
  _asm push 0xdc
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm sub eax, 0xa
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm sub eax, 0xa
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 5
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm sub eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm sub eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 3
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm jmp L0045e64f
L0045e7a1:
  _asm push 0xc8
  _asm push 0x258
  _asm push 0x8c
  _asm push 0x1e
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_006909e4
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm jmp L0045e7ce
L0045e7ca:
  _asm add dword ptr [ebp - 0x2c], 0x18
L0045e7ce:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_00681192
  _asm sub eax, 0x18
  _asm cmp eax, dword ptr [ebp - 0x2c]
  _asm jle L0045e8a6
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680600]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680602]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x18], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680620]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ax, word ptr [eax*4 + 0x680622]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm cmp eax, ecx
  _asm jl L0045e83e
  _asm mov eax, ecx
L0045e83e:
  _asm mov dword ptr [ebp - 0x24], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm cmp eax, ecx
  _asm jl L0045e851
  _asm mov eax, ecx
L0045e851:
  _asm sub eax, 0xa
  _asm mov dword ptr [ebp - 0x28], eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm cmp eax, ecx
  _asm jg L0045e867
  _asm mov eax, ecx
L0045e867:
  _asm add eax, 5
  _asm mov dword ptr [ebp - 0x20], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm cmp eax, ecx
  _asm jg L0045e87d
  _asm mov eax, ecx
L0045e87d:
  _asm add eax, 5
  _asm mov dword ptr [ebp - 0x30], eax
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm sub eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm sub eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm jmp L0045e7ca
L0045e8a6:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_006909e4
  _asm add eax, 8
  _asm mov word ptr DAT_006909e4, ax
  _asm cmp dword ptr DAT_006909dc, 3
  _asm jne L0045e8f6
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_00681192
  _asm xor ecx, ecx
  _asm mov cx, word ptr DAT_006909e4
  _asm cmp eax, ecx
  _asm jge L0045e8f1
  _asm call FUN_00407920
  _asm mov dword ptr DAT_006909dc, 0
  _asm jmp L0045e8f1
L0045e8f1:
  _asm jmp L0045e93a
L0045e8f6:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_006907de
  _asm xor ecx, ecx
  _asm mov cx, word ptr DAT_00681192
  _asm cmp eax, ecx
  _asm jle L0045e920
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_00681192
  _asm add eax, 8
  _asm mov word ptr DAT_00681192, ax
L0045e920:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_006909e4
  _asm cmp eax, 0x18
  _asm jl L0045e93a
  _asm mov word ptr DAT_006909e4, 0
L0045e93a:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006909d9
  _asm cmp eax, 0x32
  _asm jl L0045e957
  _asm cmp dword ptr DAT_006909dc, 3
  _asm jne L0045e98c
L0045e957:
  _asm push 1
  _asm call FUN_0045e230
  _asm add esp, 4
  _asm mov al, byte ptr DAT_006909d9
  _asm mov byte ptr [ebp - 0x34], al
  _asm inc byte ptr DAT_006909d9
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x34]
  _asm cmp eax, 0x31
  _asm jl L0045e987
  _asm mov dword ptr DAT_006909dc, 4
L0045e987:
  _asm jmp L0045ebc1
L0045e98c:
  _asm cmp dword ptr DAT_006909dc, 4
  _asm jne L0045ea72
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6907e0]
  _asm cmp eax, dword ptr DAT_00680f80
  _asm jle L0045e9ce
  _asm inc dword ptr DAT_00680f80
  _asm jmp L0045e9fe
L0045e9ce:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6907e0]
  _asm cmp eax, dword ptr DAT_00680f80
  _asm jge L0045e9fe
  _asm dec dword ptr DAT_00680f80
L0045e9fe:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x680f90]
  _asm cmp eax, dword ptr DAT_00680f7c
  _asm jle L0045ea33
  _asm inc dword ptr DAT_00680f7c
  _asm jmp L0045ea63
L0045ea33:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x680f90]
  _asm cmp eax, dword ptr DAT_00680f7c
  _asm jge L0045ea63
  _asm dec dword ptr DAT_00680f7c
L0045ea63:
  _asm push 1
  _asm call FUN_0045e230
  _asm add esp, 4
  _asm jmp L0045ebc1
L0045ea72:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6907e0]
  _asm mov dword ptr DAT_00680f80, eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*2]
  _asm movsx eax, word ptr [eax + ecx*4 + 0x680f90]
  _asm mov dword ptr DAT_00680f7c, eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4796]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4798]
  _asm mov dword ptr [ebp - 4], eax
  _asm cmp dword ptr [ebp - 0xc], 1
  _asm jge L0045eb28
  _asm cmp dword ptr [ebp - 4], 1
  _asm jge L0045eb28
  _asm sub dword ptr DAT_00680f80, 0x19
  _asm sub dword ptr DAT_00680f7c, 0x19
L0045eb28:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm cmp dword ptr [ebp - 4], eax
  _asm jge L0045eb78
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm sub eax, dword ptr [ebp - 4]
  _asm cmp eax, 0x1e
  _asm jle L0045eb73
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm sub ecx, dword ptr [ebp - 4]
  _asm add ecx, 0xf
  _asm sar ecx, 2
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr DAT_00680f80, eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm sub ecx, dword ptr [ebp - 4]
  _asm add ecx, 0xf
  _asm sar ecx, 2
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr DAT_00680f7c, eax
L0045eb73:
  _asm jmp L0045ebb7
L0045eb78:
  _asm mov eax, dword ptr [ebp - 4]
  _asm sub eax, dword ptr [ebp - 0xc]
  _asm cmp eax, 0x1e
  _asm jle L0045ebb7
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 4]
  _asm sub ecx, dword ptr [ebp - 0xc]
  _asm add ecx, 0xf
  _asm sar ecx, 2
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr DAT_00680f80, eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 4]
  _asm sub ecx, dword ptr [ebp - 0xc]
  _asm add ecx, 0xf
  _asm sar ecx, 2
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr DAT_00680f7c, eax
L0045ebb7:
  _asm push 1
  _asm call FUN_0045e230
  _asm add esp, 4
L0045ebc1:
  ;
}
