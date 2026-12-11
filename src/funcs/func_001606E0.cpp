/* sym: ??1String@@QAE@XZ = 0x001606E0 */
void __cdecl operator delete(void *memory) throw();

// A std::string: the characters live in the 16-byte buffer while they fit (fewer than 16 reserved).
struct String {
    ~String();
    char *pointer()
    {
        return reserved >= 16 ? text.pointer : text.buffer;
    }
    void tidy()
    {
        reserved = 15;
        pointer()[size = 0] = 0;
    }

    char allocator;
    union {
        char buffer[16];
        char *pointer;
    } text;
    unsigned int size;
    unsigned int reserved;
};

// Destructor: frees a characters block, if one was taken, and leaves the string empty in its buffer (the body the
// exception units 0x160E20 / 0x160F00 inline).
String::~String()
{
    if (reserved >= 16)
        operator delete(text.pointer);
    tidy();
}
