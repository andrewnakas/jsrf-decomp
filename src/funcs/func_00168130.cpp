void *__cdecl operator new[](unsigned int);
void __cdecl operator delete[](void *);
struct Guid;
struct Unknown;
struct Sound;
extern const Guid data_001E391C, data_001E38FC;
struct Interface_002589F4 {
    virtual long __stdcall slot0(const Guid &, void **);
};
struct SoundOwner {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(const Guid &, void **);
};
struct Interface_001E3F44 {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *, unsigned long, unsigned long *, unsigned long);
    virtual void slot5();
    virtual void slot6();
    virtual long __stdcall slot7(unsigned __int64 *);
};
long __stdcall func_00176630(void *, void *, void *, void *, void *, Interface_001E3F44 **, Unknown *);
unsigned long __stdcall func_0019E4DC(Sound *);
long __stdcall func_0019F05C(Sound *, const void *, unsigned long, void *, void **);
// Loads a sound image from a file.
long __stdcall func_00168130(Interface_002589F4 *sound, const char *path, void **argument)
{
    SoundOwner *owner;
    Sound *inner;
    Interface_001E3F44 *file;
    unsigned __int64 size;
    long result = sound->slot0(data_001E391C, (void **)&owner);
    if (result >= 0) {
        result = owner->slot3(data_001E38FC, (void **)&inner);
        if (result >= 0) {
            result = func_00176630(0, 0, (void *)path, 0, (void *)4, &file, 0);
            if (result >= 0) {
                result = file->slot7(&size);
                if (result >= 0) {
                    unsigned long length = (unsigned long)size;
                    char *data = new char[length];
                    result = file->slot4(data, length, 0, 2);
                    if (result >= 0)
                        result = func_0019F05C(inner, data, length, argument, (void **)&path);
                    delete[] data;
                }
                if (file) { file->slot2(); file = 0; }
            }
            if (inner) { func_0019E4DC(inner); inner = 0; }
        }
        if (owner) owner->slot2();
    }
    return result;
}
