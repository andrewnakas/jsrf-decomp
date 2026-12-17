extern "C" void *memset(void *destination, int value, unsigned int size);

long __stdcall func_00199A30(unsigned int adapter, unsigned long type, void *caps);
void __stdcall func_0018E440(unsigned long size, unsigned long kickSize);
unsigned long __stdcall func_00147303();
unsigned long __stdcall func_0014732C();
unsigned long __stdcall func_001472FB();
long __stdcall func_0018E460(unsigned long adapter, unsigned long type, unsigned long window, unsigned long flags,
                             void *settings, unsigned long *device);
// Inline form of the create call: the copies of its arguments show in the registers retail uses around it.
static inline long CreateDevice(unsigned long adapter, unsigned long type, unsigned long window, unsigned long flags,
                                void *settings, unsigned long *device)
{
    return func_0018E460(adapter, type, window, flags, settings, device);
}
long __stdcall func_0018D040(void *settings);
long __stdcall func_0018D620(int index, unsigned long type, void **surface);
unsigned long __stdcall func_00192990(void *object);
long __stdcall func_0018DA70(void **surface);

extern unsigned long data_00265000[0x35];
extern unsigned long data_002650D4;


struct Params {
    unsigned long size;
    unsigned long value_04;
    unsigned long width;
    unsigned long height;
    unsigned long value_10;
    unsigned long count_14;
    unsigned long mode_18;
    unsigned long value_1C;
    unsigned long value_20;
    unsigned long wait_24;
    unsigned long value_28;
    unsigned long value_2C;
    unsigned long value_30;
    unsigned long value_34;
    unsigned long bufferSize;
    unsigned long blockSize;
};

struct Settings {
    unsigned long width;
    unsigned long height;
    unsigned long format;
    unsigned long count;
    unsigned long value_10;
    unsigned long value_14;
    unsigned long value_18;
    unsigned long value_1C;
    unsigned long value_20;
    unsigned long depthFormat;
    unsigned long value_28;
    unsigned long rate;
    unsigned long value_30;
    unsigned long unknown_34[4];
};

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), 0xE4 bytes.
struct Object_001E0F00 {
    long func_00156AB0(const Params *params, unsigned long flags);

    char unknown_00[0x24];
    void *surface_24;
    void *surface_28;
    unsigned long value_2C;
    unsigned long width;
    unsigned long height;
    unsigned long format;
    unsigned long depthFormat;
    char unknown_40[0x44];
    unsigned long value_84;
    unsigned long value_88;
    unsigned long value_8C;
    unsigned long value_90;
    unsigned long value_94;
    unsigned long value_98;
    unsigned long value_9C;
    unsigned long value_A0;
    unsigned long value_A4;
};

// Queries device capabilities into data_00265000, populates device feature flags, builds presentation parameters from
// params and Xbox video mode queries, and creates or resets the Direct3D device.
long Object_001E0F00::func_00156AB0(const Params *params, unsigned long flags)
{
    memset(data_00265000, 0, sizeof(data_00265000));
    long status = func_00199A30(0, 1, data_00265000);
    if (status >= 0) {
        if (data_00265000[0x2f])
            value_84 = data_00265000[0x2f];
        else
            value_84 = 1;
        if (*(float *)&data_00265000[0x2c] > 1.0f)
            value_88 = 1;
        if (data_00265000[0x31] >= 0xfffe0100)
            value_8C = 1;
        if (data_00265000[0x33] >= 0xffff0100)
            value_90 = 1;
        if (data_00265000[0x2b] >= 2)
            value_94 = 1;
        if (data_00265000[0x24] & 0x600000)
            value_98 = 1;
        if (data_00265000[0x0f] & 0x2000)
            value_9C = 1;
        if (data_00265000[0x0f] & 0x400)
            value_A0 = 1;
        if (data_00265000[0x09] & 0x100)
            value_A4 = 1;

        if (params->size == 0x40) {
            unsigned long block = params->blockSize;
            if ((block & (block - 1)) != 0)
                return 0x80070057;
            unsigned long push = params->bufferSize;
            if (push % block != 0)
                return 0x80070057;
            func_0018E440(push, block);
        }

        Settings settings;
        memset(&settings, 0, sizeof(settings));
        unsigned long videoStandard = func_00147303();
        unsigned long videoFlags = func_0014732C();
        unsigned long region = func_001472FB();

        settings.width = width;
        settings.height = height;
        settings.format = format;
        settings.count = params->count_14;
        settings.value_10 = 0x11;
        if (params->mode_18) {
            if (params->mode_18 != 1)
                settings.value_10 = params->mode_18;
            settings.value_14 = 1;
        } else {
            settings.value_14 = 3;
        }
        settings.value_18 = 0;
        settings.value_1C = 0;
        settings.value_20 = 1;
        settings.depthFormat = depthFormat;
        settings.value_28 = 0;
        settings.rate = 0;
        settings.value_30 = params->wait_24 ? 1 : 0x80000000;

        if ((videoStandard == 2 || videoStandard == 1) && videoFlags == 0 && width == 640 && height == 480)
            settings.value_28 = 0x100;
        if (videoStandard == 3 && (videoFlags & 0x40))
            settings.rate = 60;
        if (region == 1) {
            if (width == 640 && height == 480)
                settings.value_28 = ((unsigned char)videoFlags & 8) ? 0x40 : 0x20;
            if ((videoFlags & 2) && width == 1280 && height == 720)
                settings.value_28 = 0x50;
            if ((videoFlags & 4) && width == 1920 && height == 1080)
                settings.value_28 = 0x30;
        }

        long result;
        if (flags)
            result = CreateDevice(0, 1, value_2C, 0x40, &settings, &data_002650D4);
        else
            result = func_0018D040(&settings);

        if (result >= 0) {
            func_0018D620(0, 0, &surface_24);
            func_00192990(surface_24);
            func_0018DA70(&surface_28);
            func_00192990(surface_28);
        }
        return result;
    } else {
        return status;
    }
}
