extern "C" void *memset(void *to, int value, unsigned int size);

long func_0014C910();

extern unsigned long data_00264BB4[8];
extern unsigned long data_00264BD4;

// Runs the setup at 0x14C910 and, when it succeeds, clears the value at 0x264BD4 and the eight words at 0x264BB4.
// Returns the setup's failure code, or 0.
long __stdcall func_0014CAA0()
{
    long result = func_0014C910();
    if (result < 0)
        return result;
    data_00264BD4 = 0;
    memset(data_00264BB4, 0, sizeof(data_00264BB4));
    return 0;
}
