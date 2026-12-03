/* sym: ?func_00158A50@Object_001E1508@@UAGJK@Z = 0x0015B570 */
struct Vector4 { unsigned long x, y, z, w; };
struct Object_001E14D8 {
    virtual long __stdcall func_00158A50(unsigned long value);
    char unknown_04[0x118];
    Vector4 *next;
    unsigned int count;
};
struct Object_001E1508 : Object_001E14D8 {
    virtual long __stdcall func_00158A50(unsigned long value);
};

// Appends one four-word entry to the current output and advances the count.
long __stdcall Object_001E1508::func_00158A50(unsigned long value)
{
    const Vector4 *source = (const Vector4 *)value;
    Vector4 *destination = next;
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
    destination->w = source->w;
    ++count;
    ++next;
    return 0;
}
