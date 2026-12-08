// The save title func_0002D570 opens ("GRAFFITINNN").
extern unsigned short data_00230D9C[];

// Writes the save title of graffiti `slot` into 0x230D9C: L"GRAFFITI" and the three digits of slot + 1.
void func_0002D480(int slot)
{
    int number = slot + 1;
    unsigned short hundreds;
    unsigned short tens;
    unsigned short ones;
    if (number >= 100)
    {
        hundreds = number / 100;
        tens = (number - number / 100 * 100) / 10;
        ones = number - hundreds * 100 - tens * 10;
    }
    else
    {
        hundreds = 0;
        if (number >= 10)
        {
            tens = number / 10;
            ones = number - tens * 10;
        }
        else
        {
            tens = 0;
            // Retail masks the single digit to its low four bits (and ecx, 0xf).
            ones = number & 0xf;
        }
    }
    data_00230D9C[0] = 'G';
    data_00230D9C[1] = 'R';
    data_00230D9C[2] = 'A';
    data_00230D9C[3] = 'F';
    data_00230D9C[4] = 'F';
    data_00230D9C[5] = 'I';
    data_00230D9C[6] = 'T';
    data_00230D9C[7] = 'I';
    data_00230D9C[8] = hundreds + '0';
    data_00230D9C[9] = tens + '0';
    data_00230D9C[10] = ones + '0';
    data_00230D9C[11] = 0;
}
