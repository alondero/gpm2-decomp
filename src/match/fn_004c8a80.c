// MATCH: exact
// Oracle function at virtual address 0x004c8a80. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069cf0c;
extern int DAT_0069eb24;
extern int DAT_006adb1e;
int FUN_004c3c40();
int memset();
int rand();

int FUN_004c8a80()
{
  unsigned char local_pad[124];

  _asm mov dword ptr [ebp - 0xc], 0xfffffffe
  _asm call rand
  _asm shl eax, 4
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x18], eax
  _asm mov dword ptr [ebp - 0x14], 2
  _asm mov dword ptr [ebp - 4], 0xfffffffe
  _asm mov dword ptr [ebp - 0x78], 0
  _asm mov dword ptr [ebp - 0x74], 0xffffffff
  _asm jmp L004c8b94
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x74], eax
  _asm mov dword ptr [ebp - 0x70], 0
  _asm jmp L004c8ae9
L004c8ae6:
  _asm inc dword ptr [ebp - 0x70]
L004c8ae9:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, dword ptr [ebp - 0x70]
  _asm jle L004c8b2d
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0x74]
  _asm jne L004c8b28
  _asm mov dword ptr [ebp - 0x70], 0
  _asm inc dword ptr [ebp - 0x74]
  _asm cmp dword ptr [ebp - 0x74], 0x14
  _asm jne L004c8b28
  _asm mov dword ptr [ebp - 0x74], 0
L004c8b28:
  _asm jmp L004c8ae6
L004c8b2d:
  _asm mov byte ptr DAT_0069cf0c, 0x11
  _asm call rand
  _asm mov ecx, eax
  _asm shl ecx, 4
  _asm mov ebx, 0x7fff
  _asm add eax, ecx
  _asm cdq
  _asm idiv ebx
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov dword ptr [ebp - 0x70], 0x10
  _asm jmp L004c8b5a
L004c8b57:
  _asm dec dword ptr [ebp - 0x70]
L004c8b5a:
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm cmp dword ptr [ebp - 0x78], eax
  _asm jge L004c8b81
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm mov ax, word ptr [eax*2 + 0x69cf0c]
  _asm mov ecx, dword ptr [ebp - 0x70]
  _asm mov word ptr [ecx*2 + 0x69cf0e], ax
  _asm jmp L004c8b57
L004c8b81:
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm mov ecx, dword ptr [ebp - 0x78]
  _asm mov word ptr [ecx*2 + 0x69cf0e], ax
  _asm jmp L004c8c0b
L004c8b94:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, 0x11
  _asm jne L004c8c0b
  _asm mov byte ptr DAT_0069cf0c, 0x10
L004c8bab:
  _asm call rand
  _asm shl eax, 4
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm cmp dword ptr [ebp - 0x78], eax
  _asm je L004c8bab
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm mov dword ptr [ebp - 0x74], eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm mov dword ptr [ebp - 0x70], eax
  _asm jmp L004c8be6
L004c8be3:
  _asm inc dword ptr [ebp - 0x70]
L004c8be6:
  _asm cmp dword ptr [ebp - 0x70], 0x11
  _asm jge L004c8c0b
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm mov ax, word ptr [eax*2 + 0x69cf10]
  _asm mov ecx, dword ptr [ebp - 0x70]
  _asm mov word ptr [ecx*2 + 0x69cf0e], ax
  _asm jmp L004c8be3
L004c8c0b:
  _asm call rand
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0069cf0c
  _asm imul eax, ecx
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm cmp dword ptr [ebp - 8], eax
  _asm je L004c8c0b
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov dword ptr [ebp - 0x70], 0
  _asm jmp L004c8c57
L004c8c54:
  _asm inc dword ptr [ebp - 0x70]
L004c8c57:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, dword ptr [ebp - 0x70]
  _asm jle L004c8ccf
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0x10]
  _asm je L004c8caf
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm cmp dword ptr [ebp - 0x74], eax
  _asm je L004c8caf
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0x10]
  _asm je L004c8caf
  _asm mov eax, dword ptr [ebp - 8]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0x10]
  _asm jne L004c8cca
L004c8caf:
  _asm mov dword ptr [ebp - 0x70], 0
  _asm inc dword ptr [ebp - 0x10]
  _asm cmp dword ptr [ebp - 0x10], 0x14
  _asm jne L004c8cca
  _asm mov dword ptr [ebp - 0x10], 0
L004c8cca:
  _asm jmp L004c8c54
L004c8ccf:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm mov dword ptr [ebp - 0x6c], eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov word ptr [ecx*2 + 0x69cf0e], ax
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 0x1e
  _asm jge L004c8ddb
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov dword ptr [ebp - 0x70], 0
  _asm jmp L004c8d2f
L004c8d2c:
  _asm inc dword ptr [ebp - 0x70]
L004c8d2f:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, dword ptr [ebp - 0x70]
  _asm jle L004c8dbf
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0xc]
  _asm je L004c8d9f
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm cmp dword ptr [ebp - 0x74], eax
  _asm je L004c8d9f
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm cmp dword ptr [ebp - 0xc], eax
  _asm je L004c8d9f
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm cmp dword ptr [ebp - 0x6c], eax
  _asm je L004c8d9f
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0xc]
  _asm je L004c8d9f
  _asm mov eax, dword ptr [ebp - 8]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0xc]
  _asm jne L004c8dba
L004c8d9f:
  _asm mov dword ptr [ebp - 0x70], 0
  _asm inc dword ptr [ebp - 0xc]
  _asm cmp dword ptr [ebp - 0xc], 0x14
  _asm jne L004c8dba
  _asm mov dword ptr [ebp - 0xc], 0
L004c8dba:
  _asm jmp L004c8d2c
L004c8dbf:
  _asm mov eax, dword ptr [ebp - 8]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, dword ptr [ebp - 8]
  _asm mov word ptr [ecx*2 + 0x69cf0e], ax
L004c8ddb:
  _asm push 0x50
  _asm push 0
  _asm lea eax, [ebp - 0x68]
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0x70], 0
  _asm jmp L004c8dfa
L004c8df7:
  _asm inc dword ptr [ebp - 0x70]
L004c8dfa:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, dword ptr [ebp - 0x70]
  _asm jle L004c8e1e
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm inc dword ptr [ebp + eax*4 - 0x68]
  _asm jmp L004c8df7
L004c8e1e:
  _asm mov dword ptr [ebp - 0x70], 0
  _asm jmp L004c8e2d
L004c8e2a:
  _asm inc dword ptr [ebp - 0x70]
L004c8e2d:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, dword ptr [ebp - 0x70]
  _asm jle L004c8ee7
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp dword ptr [ebp + eax*4 - 0x68], 1
  _asm jle L004c8ee2
  _asm mov dword ptr [ebp - 0x7c], 0
  _asm jmp L004c8e62
L004c8e5f:
  _asm inc dword ptr [ebp - 0x7c]
L004c8e62:
  _asm cmp dword ptr [ebp - 0x7c], 0x14
  _asm jge L004c8ee2
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm cmp dword ptr [ebp + eax*4 - 0x68], 0
  _asm jne L004c8edd
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0x10]
  _asm jne L004c8ea1
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm jmp L004c8ec3
L004c8ea1:
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm cmp eax, dword ptr [ebp - 0xc]
  _asm jne L004c8ec3
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm mov dword ptr [ebp - 0xc], eax
L004c8ec3:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov ecx, dword ptr [ebp - 0x70]
  _asm mov word ptr [ecx*2 + 0x69cf0e], ax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm inc dword ptr [ebp + eax*4 - 0x68]
  _asm jmp L004c8ee2
L004c8edd:
  _asm jmp L004c8e5f
L004c8ee2:
  _asm jmp L004c8e2a
L004c8ee7:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004c8f0e
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm movsx ecx, word ptr DAT_0069eb24
  _asm inc ecx
  _asm cmp eax, ecx
  _asm jle L004c8f34
L004c8f0e:
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm push 4
  _asm push 1
  _asm push 0
  _asm push 4
  _asm call FUN_004c3c40
  _asm add esp, 0x28
L004c8f34:
  ;
}
