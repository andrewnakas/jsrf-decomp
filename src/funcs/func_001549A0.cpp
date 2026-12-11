extern "C" void *memset(void *destination, int value, unsigned int size);

void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);
long __stdcall func_00199A60(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                             unsigned long usage, unsigned long resourceType, unsigned long checkFormat);

extern void *data_0022E740[16];
extern unsigned char data_00264F38[];
extern unsigned char data_00264F50[];
extern void **data_00264F68;
extern void **data_00264F6C;
extern int data_00264F70;
extern unsigned long data_00264F78[0x20];

struct Formats_00199A60 {
    static long supported(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                                  unsigned long usage, unsigned long resourceType, unsigned long checkFormat)
    {
        return func_00199A60(adapter, deviceType, adapterFormat, usage, resourceType, checkFormat);
    }
};

// What the device is set up with: the entry count is at +0x28.
struct Params {
    unsigned long unknown_00[10];
    unsigned long count;
    unsigned long unknown_2C[3];
};

// The rendering device wrapper (table 0x1E0F00).
struct Object_001E0F00 {
    long func_001549A0(const Params *params, unsigned long format);
};

// Allocates the tracking arrays for params->count entries, probes texture and volume-texture format
// support into data_00264F50 and data_00264F38, and initializes data_00264F68..data_00264F78.
long Object_001E0F00::func_001549A0(const Params *params, unsigned long format)
{
    data_0022E740[0] = (void *)format;
    unsigned long bytes = params->count * 9;
    void *memory = func_00145A2F(0, bytes, 0x3000, 4);
    if (memory) {
        memset(memory, 0, bytes);

        memset(data_00264F50, 0, 0x16);
        unsigned long i;
        for (i = 0; i < 16; ++i) {
            if (Formats_00199A60::supported(0, 1, format, 0, 3, (unsigned long)data_0022E740[i]) >= 0)
                data_00264F50[i] = 0xff;
        }

        memset(data_00264F38, 0, 0x16);
        for (i = 0; i < 16; ++i) {
            if (Formats_00199A60::supported(0, 1, format, 0, 4, (unsigned long)data_0022E740[i]) >= 0)
                data_00264F38[i] = 0xff;
        }

        data_00264F68 = (void **)memory;
        data_00264F6C = (void **)memory + params->count;
        data_00264F70 = (int)params->count;
        memset(data_00264F78, 0, sizeof(data_00264F78));
        return 0;
    } else {
        data_00264F68 = 0;
        data_00264F6C = 0;
        data_00264F70 = 0;
        return 0x8007000e;
    }
}
