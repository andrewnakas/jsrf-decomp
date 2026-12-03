/* sym: ??0Object_001E406C@@QAE@PAUUnknown@@@Z = 0x001792C0 */
struct Unknown;
struct Object_001E406C {
    Object_001E406C(Unknown *);
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(void *);
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual long __stdcall slot7(unsigned __int64 *);
    char unknown_04[0x154];
};
struct Object_001E3FB0 {
    virtual void slot0();
    char unknown_04[8];
    Object_001E406C *inner;
    unsigned long first, last;
    virtual long __stdcall func_00176D30(void *);
};
// Creates the underlying stream, opens it, and records its size; releases it on failure.
long __stdcall Object_001E3FB0::func_00176D30(void *argument)
{
    if (inner) return 0x800401f1;
    inner = new Object_001E406C(0);
    if (!inner) return 0x8007000e;
    long result = inner->slot3(argument);
    if (result >= 0 || result == (long)0x800401f1) {
        unsigned __int64 length;
        result = inner->slot7(&length);
        if (result >= 0) { first = 0; last = (unsigned long)length; }
    }
    if (result < 0 && inner) { inner->slot2(); inner = 0; }
    return result;
}
