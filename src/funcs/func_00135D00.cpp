struct Object_00136270 {
    void func_00135D00(int kind, int value);
};

// The save title the graffiti save code opens ("GRAFFITINNN").
extern unsigned short data_0025E338[12];

// Writes L"GRAFFITI" and the three digits of value + 1 into 0x25E338. `kind` (0 for memory units, 1 for the
// hard disk) is not read.
void Object_00136270::func_00135D00(int kind, int value)
{
    value++;
    unsigned short hundreds;
    unsigned short tens;
    unsigned short ones;
    if (value >= 100) {
        hundreds = value / 100;
        tens = (value - value / 100 * 100) / 10;
        ones = value - hundreds * 100 - tens * 10;
    } else {
        hundreds = 0;
        if (value >= 10) {
            tens = value / 10;
            ones = value - tens * 10;
        } else {
            tens = 0;
            ones = value & 0xf;
        }
    }
    data_0025E338[0] = 'G';
    data_0025E338[1] = 'R';
    data_0025E338[2] = 'A';
    data_0025E338[3] = 'F';
    data_0025E338[4] = 'F';
    data_0025E338[5] = 'I';
    data_0025E338[6] = 'T';
    data_0025E338[7] = 'I';
    data_0025E338[8] = hundreds + '0';
    data_0025E338[9] = tens + '0';
    data_0025E338[10] = ones + '0';
    data_0025E338[11] = 0;
}
