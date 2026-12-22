struct Object_00120420 {
    char unknown_000[0x210];
    int number;

    void func_0012CB40(int kind, int value);
};

// The name "GRAFFITI" and three digits.
extern unsigned short data_0025B0E8[12];

// Keeps value + 1 at 0x210 and writes "GRAFFITI" and that number in three digits into data_0025B0E8.
void Object_00120420::func_0012CB40(int kind, int value)
{
    value++;
    number = value;
    unsigned short hundreds;
    unsigned short tens;
    unsigned short ones;
    if (value >= 100)
    {
        hundreds = value / 100;
        // FAKEMATCH: both arms are the same. Retail keeps the tens in ecx and the scratch values in edx (0x12CB73
        // `mov ecx, edx`, 0x12CB7F `mov edx, esi`); without the two arms the two registers are swapped.
        if (value < 1000)
        {
            tens = (value - value / 100 * 100) / 10;
        }
        else
        {
            tens = (value - value / 100 * 100) / 10;
        }
        ones = value - hundreds * 100 - tens * 10;
    }
    else
    {
        hundreds = 0;
        if (value >= 10)
        {
            tens = value / 10;
            ones = value - tens * 10;
        }
        else
        {
            tens = 0;
            ones = value & 0xf;
        }
    }
    data_0025B0E8[0] = 'G';
    data_0025B0E8[1] = 'R';
    data_0025B0E8[2] = 'A';
    data_0025B0E8[3] = 'F';
    data_0025B0E8[4] = 'F';
    data_0025B0E8[5] = 'I';
    data_0025B0E8[6] = 'T';
    data_0025B0E8[7] = 'I';
    data_0025B0E8[8] = hundreds + '0';
    data_0025B0E8[9] = tens + '0';
    data_0025B0E8[10] = ones + '0';
    data_0025B0E8[11] = 0;
}
