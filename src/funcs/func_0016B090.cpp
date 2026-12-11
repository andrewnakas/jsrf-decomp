/* sym: ??1GroupList@@QAE@XZ = 0x0016B090 */
void __cdecl operator delete(void *memory) throw();

// The objects in the voice's lists.
struct Buffer;

// The allocator of a vector, and the empty tag the library passes by value to its helpers.
struct Allocator {
};

struct Tag {
};

// A std::vector of pointers.
struct BufferList {
    Allocator allocator;
    Buffer **first;
    Buffer **last;
    Buffer **end;
};

// Destroys the lists from `first` up to `last` (each frees its block).
void func_0016AC50(BufferList *first, BufferList *last, Allocator &allocator, Tag) throw();

// A std::vector of those lists (the voice's at 0x1E3B00 +0x20).
struct GroupList {
    ~GroupList();

    Allocator allocator;
    BufferList *first;
    BufferList *last;
    BufferList *end;
};

// The out-of-line copy of the list's destructor, which the voice's constructor's unwind funclet (0x18A77B) calls:
// destroys the lists and frees the block, then empties the vector.
GroupList::~GroupList()
{
    if (first) {
        func_0016AC50(first, last, allocator, Tag());
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}
