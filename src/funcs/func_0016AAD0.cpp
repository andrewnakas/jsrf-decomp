/* sym: ??4BufferList@@QAEAAU0@ABU0@@Z = 0x0016AAD0 */
void __cdecl operator delete(void *) throw();
struct Buffer;
struct Allocator {};
struct Tag {};
Buffer **func_0016A540(Buffer **, Buffer **, Buffer **);
void **func_0017AB40(void **, void **, void **, Allocator &, Tag);
struct BufferList {
    Allocator allocator;
    Buffer **first, **last, **end;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    unsigned int capacity() const { return first == 0 ? 0 : end - first; }
    Buffer *const *begin() const { return first; }
    Buffer *const *end_() const { return last; }
    void tidy() {
        if (first) operator delete(first);
        first = 0; last = 0; end = 0;
    }
    Buffer **ucopy(Buffer **from, Buffer **to, Buffer **destination) {
        return (Buffer **)func_0017AB40((void **)from, (void **)to, (void **)destination, allocator, Tag());
    }
    bool func_0016A730(unsigned int);
    Buffer **func_0016A5A0(Buffer **, Buffer **, Buffer **);
    BufferList &operator=(const BufferList &);
};
// Assigns a vector of buffer pointers, retaining existing capacity when possible.
BufferList &BufferList::operator=(const BufferList &other)
{
    if (this != &other) {
        if (other.size() == 0) tidy();
        else if (other.size() <= size()) {
            func_0016A540((Buffer **)other.begin(), (Buffer **)other.end_(), first);
            last = first + other.size();
        } else if (other.size() <= capacity()) {
            Buffer **middle = (Buffer **)other.begin() + size();
            func_0016A540((Buffer **)other.begin(), middle, first);
            last = ucopy(middle, (Buffer **)other.end_(), last);
        } else {
            operator delete(first);
            if (func_0016A730(other.size()))
                last = func_0016A5A0((Buffer **)other.begin(), (Buffer **)other.end_(), first);
        }
    }
    return *this;
}
