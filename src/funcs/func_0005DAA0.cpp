void __cdecl operator delete(void *memory) throw();

// Frees a block allocated with operator new.
void func_0005DAA0(void *pointer)
{
    operator delete(pointer);
}
