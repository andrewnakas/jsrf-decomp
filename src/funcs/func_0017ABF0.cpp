void __cdecl operator delete(void *memory) throw();

// The objects in the voices' lists (the class whose table is at 0x1E3B00).
struct Buffer;

// The allocator of a vector.
struct Allocator {
};

// A std::vector of pointers (a voice's list at +0x10, and the elements of the list at +0x20).
struct BufferList {
    // Frees the block and leaves the vector empty (the library's copy of the vectors' destructor, which every vector of
    // pointers here shares).
    void func_0017ABF0();

    Allocator allocator;
    Buffer **first;
    Buffer **last;
    Buffer **end;
};

// Frees the block, if any, and clears the three pointers (the body MGameInput8's device lists inline in their
// destructors, 0x160C30).
void BufferList::func_0017ABF0()
{
    if (first)
        operator delete(first);
    first = 0;
    last = 0;
    end = 0;
}
