struct Object_0006E0B0 {
    void func_0006E0B0(unsigned int index, int value);
    void func_0006E0D0(unsigned int index, int value);
};

// The object at 0x252790 (see func_00012390); its tables at +0xfec / +0x1014 are set by func_0006E0B0 / func_0006E0D0.
struct Object_0006E130 : Object_0006E0B0 {
};

extern Object_0006E130 data_00252790;

// The owner of the two ten-entry tables at +0xbf4 / +0xc1c (called from func_00051780).
struct Object_0006A730 {
    char unknown_000[0xbf4];
    int first[10];
    int second[10];

    void func_0006A730();
};

// Copies the two ten-entry tables into the object at 0x252790 (func_0006E0B0 / func_0006E0D0, entry by entry).
void Object_0006A730::func_0006A730()
{
    for (unsigned int i = 0; i < 10; i++) {
        data_00252790.func_0006E0B0(i, first[i]);
        data_00252790.func_0006E0D0(i, second[i]);
    }
}
