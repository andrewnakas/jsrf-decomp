// The 32 x 32 bit patterns, 32 words per pattern.
extern unsigned int data_0022A128[][32];

// The current pattern unpacked, one word per bit (top bit first).
extern int data_0025B120[32][32];

struct Object_00120420 {
    char unknown_0000[0xbc4];
    int cursor;

    void func_001302B0();
};

// Unpacks pattern `cursor` (+0xbc4) of the table at 0x22A128 into the 32 x 32 words at 0x25B120.
void Object_00120420::func_001302B0()
{
    for (unsigned int row = 0; row < 32; row++) {
        unsigned int bits = data_0022A128[cursor][row];
        for (int column = 0; column < 32; column++) {
            data_0025B120[row][column] = bits >> 31;
            bits <<= 1;
        }
    }
}
