struct Bits_00039F60 {
    unsigned int words[8];
};

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    char unknown_04[0xf4];
    Bits_00039F60 bits_f8;
    Bits_00039F60 bits_118;

    void func_00039F60();
};

// Copies the 256-bit set at +0xf8 over the one at +0x118.
void Object_00039BE0::func_00039F60()
{
    bits_118 = bits_f8;
}
