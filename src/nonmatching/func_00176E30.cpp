/* fuzzy: 87.6 */
struct Guid;

// The stream the object reads a window of: slot 5 moves to an absolute position, slot 6 reads the position.
struct Stream {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(long position, unsigned long origin);
    virtual long __stdcall slot6(unsigned __int64 *position);
};

// The class whose table is at 0x1E3FB0: a window from +0x10 to +0x14 of the stream at +0xc.
struct Object_001E3FB0 {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual long __stdcall func_00176E30(long offset, unsigned long origin);

    void *outer;
    long references;
    Stream *inner;
    long start;
    long end;
};

// Slot 5, seek: from the window's start (origin 0), the stream's position (1) or the window's end (2), kept inside
// the window. 0x800401F0 without a stream, 0x80070057 (invalid argument) for another origin.
long __stdcall Object_001E3FB0::func_00176E30(long offset, unsigned long origin)
{
    long result;
    if (inner) {
        unsigned __int64 current;
        long position;
        result = 0;
        if (origin == 0) {
            position = offset + start;
        } else if (origin == 1) {
            result = inner->slot6(&current);
            if (result >= 0)
                position = offset + (long)current;
        } else if (origin == 2) {
            position = offset + end;
        } else {
            result = 0x80070057;
        }
        if (result >= 0) {
            if (position < start)
                position = start;
            else if (position >= end)
                position = end;
            result = inner->slot5(position, 0);
        }
    } else {
        result = 0x800401F0;
    }
    return result;
}
