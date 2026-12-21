struct Matrix_001BA950 {
    float m[4][4];
};

extern Matrix_001BA950 **data_00264C04;

// Pops the matrix stack: the top moves down one matrix.
void __fastcall func_001BAA50()
{
    // FAKEMATCH: retail loads the stack pointer, subtracts 0x40 and stores it back through ecx
    // (0x1BAA55-0x1BAA5D: mov ecx,[eax]; sub ecx,0x40; mov [eax],ecx). The plain `(*data_00264C04)--` folds the
    // decrement into `sub dword [eax],0x40`; the volatile pointer keeps the separate load and store.
    Matrix_001BA950 *volatile *stack = data_00264C04;
    (*stack)--;
}
