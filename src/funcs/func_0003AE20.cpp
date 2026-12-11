extern "C" void *memset(void *destination, int value, unsigned int size);

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    char unknown_0004[0x14];
    unsigned int bits_18[0x10];
    unsigned int bits_58[0x10];
    unsigned int bits_98[0x10];
    char unknown_00d8[0x693c];
    unsigned int bits_6a14[0x10];

    void func_0003AE20(int type);
};

// Clears one of the four 512-bit sets.
void Object_00039BE0::func_0003AE20(int type)
{
    unsigned int *bits;
    switch (type) {
    case 0:
        bits = bits_6a14;
        break;
    case 1:
        bits = bits_18;
        break;
    case 2:
        bits = bits_58;
        break;
    case 3:
        bits = bits_98;
        break;
    }
    memset(bits, 0, sizeof(bits_18));
}
