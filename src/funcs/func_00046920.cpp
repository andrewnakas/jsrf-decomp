struct Block_00046920 {
    int words[0x1c];
};

extern Block_00046920 data_001F9358;

struct Object_00046920 {
    void func_00046920(Block_00046920 *out);
};

// Copies the 0x70-byte block at 0x1F9358 out.
void Object_00046920::func_00046920(Block_00046920 *out)
{
    *out = data_001F9358;
}
