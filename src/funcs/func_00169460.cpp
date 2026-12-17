/* sym: ??0Object_001E3B00@@QAE@PAUUnknown@@@Z = 0x0016B100 */
void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *) throw();
struct Unknown;
struct Sound;
struct Description;
struct Voice {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(Sound *, const Description *);
};
struct Object_001E3B00 : Voice {
    Object_001E3B00(Unknown *);
    char unknown_04[0x2c];
};
// The vector of voices; its operator[] goes through the iterator, as the library's does.
struct VoiceList {
    char allocator;
    Voice **first, **last, **end;
    struct iterator {
        Voice **pointer;
        iterator(Voice **pointer) : pointer(pointer) {}
        Voice *&operator*() const { return *pointer; }
        iterator operator+(unsigned int n) const { return iterator(pointer + n); }
        iterator &operator+=(unsigned int n) { pointer += n; return *this; }
    };
    iterator begin() { return iterator(first); }
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    Voice *&operator[](unsigned int index) { return *(begin() + index); }
    void func_00169360(unsigned int, Voice *);
};
struct MGameSound8 {
    virtual void slot0();
    char unknown_04[0x10];
    Sound *sound;
    unsigned long unknown_18;
    VoiceList voices;
    virtual long __stdcall func_00169460(unsigned int, void *, Voice **);
};
// Creates and initialises a voice at the requested free index, returning an optional reference.
long __stdcall MGameSound8::func_00169460(unsigned int index, void *argument, Voice **output)
{
    long result;
    if (index < voices.size() && voices[index]) result = 0x800401f1;
    else {
        Object_001E3B00 *voice = new Object_001E3B00(0);
        if (!voice) result = 0x8007000e;
        else {
            result = voice->slot3(sound, (const Description *)argument);
            if (result >= 0) {
                if (index >= voices.size()) voices.func_00169360(index + 1, 0);
                voices[index] = voice;
                if (output) {
                    voice->slot1();
                    *output = voice;
                }
            } else voice->slot2();
        }
    }
    return result;
}
