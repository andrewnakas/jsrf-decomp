struct Vector4 { unsigned long x, y, z, w; };

struct Object_001E1598 {
    virtual long __stdcall func_00158DB0(const Vector4 *value);
    char unknown_04[12];
    Vector4 *next;
    unsigned int count;
};

// Appends one four-word entry to the current output and advances the count.
long __stdcall Object_001E1598::func_00158DB0(const Vector4 *value)
{
    Vector4 *destination = next;
    destination->x = value->x;
    destination->y = value->y;
    destination->z = value->z;
    destination->w = value->w;
    ++count;
    ++next;
    return 0;
}
