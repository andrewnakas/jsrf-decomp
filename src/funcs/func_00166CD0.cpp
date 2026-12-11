extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Guid {
    unsigned long data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
};

extern const Guid data_001E4CA4;
extern char data_001BC860[];

#pragma pack(push, 1)
struct Capabilities_00166CD0 {
    unsigned char subType;
    unsigned short reserved;
    unsigned short buttons;
    unsigned char analogButtons[8];
    short thumbs[4];
    char unknown_15[0x10];
};
#pragma pack(pop)

struct DeviceCaps_00166CD0 {
    unsigned long size;
    unsigned long flags;
    unsigned long type;
    unsigned long axes;
    unsigned long buttons;
    unsigned long povs;
    unsigned long unknown_18[5];
};

struct DeviceProduct_00166CD0 {
    unsigned long subType;
    unsigned long type;
    unsigned long unknown_08[2];
};

struct DeviceInfo_00166CD0 {
    unsigned long size;
    Guid instance;
    DeviceProduct_00166CD0 product;
    unsigned long type;
    char instanceName[260];
    char productName[260];
    Guid driver;
    unsigned short usagePage;
    unsigned short usage;
};

struct DeviceObject_00166CD0 {
    char unknown_00[0x18];
    unsigned long type;
    char unknown_1c[0x120];
};

extern const DeviceObject_00166CD0 data_001E21D0[0x11];

struct Axis_00166CD0 {
    const DeviceObject_00166CD0 *object;
    long min;
    long max;
    unsigned long deadZone;
};

void *__stdcall func_001C3BA1(void *type, unsigned long port, unsigned long slot, void *parameters);
unsigned long __stdcall func_001C3C22(void *device, Capabilities_00166CD0 *capabilities);
int __stdcall func_001C3C16(void *device);
unsigned long __stdcall func_00146401();
int __cdecl func_0017CAC9(char *buffer, const char *format, ...);
char *__stdcall func_00148126(char *destination, const char *source);

// The class whose table is at 0x1E3828: input device wrapper (0x480 bytes).
struct Object_001E3828 {
    virtual void __stdcall slot0();

    char unknown_04[0x10];
    void *device;
    unsigned long instance;
    unsigned long port;
    unsigned long objectCount;
    const DeviceObject_00166CD0 *objects;
    char unknown_28[8];
    DeviceCaps_00166CD0 caps;
    DeviceInfo_00166CD0 info;
    char unknown_2a0[0x18];
    Capabilities_00166CD0 capabilities;
    char unknown_2dd[0x97];
    Axis_00166CD0 axes[8];
};

static __forceinline long initDevice(Object_001E3828 *self)
{
    unsigned long error = func_001C3C22(self->device, &self->capabilities);
    if (error == 0) {
        unsigned long subType = self->capabilities.subType;
        unsigned long type = (unsigned short)(subType << 8) | 0x80;
        memset(&self->info, 0, sizeof(self->info));
        self->info.size = sizeof(self->info);
        self->info.instance.data1 = self->instance;
        self->info.type = type;
        self->info.instance.data2 = (unsigned short)(self->port + 1);
        self->info.product.subType = subType;
        self->info.product.type = *(unsigned long *)data_001BC860;
        switch (subType) {
        case 1:
            func_0017CAC9(self->info.instanceName, "Gamepad %ld", self->port + 1);
            func_00148126(self->info.productName, "Microsoft Xbox Standard game pad");
            break;
        case 2:
            func_0017CAC9(self->info.instanceName, "Gamepad %ld", self->port + 1);
            func_00148126(self->info.productName, "Microsoft Xbox Alternative game pad");
            break;
        case 0x10:
            func_0017CAC9(self->info.instanceName, "Wheel %ld", self->port + 1);
            func_00148126(self->info.productName, "Microsoft Xbox Standard Wheel");
            break;
        case 0x20:
            func_0017CAC9(self->info.instanceName, "ArcadeStick %ld", self->port + 1);
            func_00148126(self->info.productName, "Microsoft Xbox Arcade Stick");
            break;
        case 0x21:
            func_0017CAC9(self->info.instanceName, "DigitalArcadeStick %ld", self->port + 1);
            func_00148126(self->info.productName, "Microsoft Xbox Digital Arcade Stick");
            break;
        case 0x30:
            func_0017CAC9(self->info.instanceName, "FlightStick %ld", self->port + 1);
            func_00148126(self->info.productName, "Microsoft Xbox Flight Stick");
            break;
        case 0x40:
            func_0017CAC9(self->info.instanceName, "SnowBoard %ld", self->port + 1);
            func_00148126(self->info.productName, "Microsoft Xbox Snow Board");
            break;
        default:
            func_0017CAC9(self->info.instanceName, "Unknown %ld", self->port + 1);
            func_00148126(self->info.productName, "Unknown Device");
            break;
        }
        self->info.driver = data_001E4CA4;
        self->info.usagePage = 0;
        self->info.usage = 0;
        memset(&self->caps, 0, sizeof(self->caps));
        self->caps.size = sizeof(self->caps);
        self->caps.flags = 0;
        self->caps.type = type;
        self->caps.axes = 0;
        self->caps.buttons = 0;
        self->caps.povs = 0;
        self->caps.unknown_18[0] = 0;
        self->caps.unknown_18[1] = 0;
        self->caps.unknown_18[2] = 0;
        self->caps.unknown_18[3] = 0;
        self->caps.unknown_18[4] = 0;
        if (self->capabilities.buttons & 0xf)
            self->caps.povs = 1;
        if (self->capabilities.buttons & 0x10)
            self->caps.buttons = 1;
        if (self->capabilities.buttons & 0x20)
            self->caps.buttons++;
        if (self->capabilities.buttons & 0x40)
            self->caps.buttons++;
        if (self->capabilities.buttons & 0x80)
            self->caps.buttons++;
        for (int i = 0; i < 8; i++) {
            if (self->capabilities.analogButtons[i] > 0x1e)
                self->caps.buttons++;
        }
        if (self->capabilities.thumbs[0])
            self->caps.axes = 1;
        if (self->capabilities.thumbs[1])
            self->caps.axes++;
        if (self->capabilities.thumbs[2])
            self->caps.axes++;
        if (self->capabilities.thumbs[3])
            self->caps.axes++;
        self->objectCount = 0x11;
        self->objects = data_001E21D0;
        for (unsigned long k = 0; k < self->objectCount; k++) {
            const DeviceObject_00166CD0 *object = &self->objects[k];
            if ((unsigned char)object->type == 3)
                self->axes[(unsigned short)(object->type >> 8)].object = object;
        }
        return 0;
    }
    long result = (long)error <= 0 ? (long)error : (long)((error & 0xFFFF) | 0x80070000);
    if (result < 0) {
        func_001C3C16(self->device);
        self->device = 0;
    }
    return result;
}

// Opens the input device on this object's port if not already open, queries its capabilities,
// populates its device info, caps (POV, digital/analog buttons, thumbstick axes), and maps the
// 0x11 object descriptors from data_001E21D0 onto axes[0..7].
long __stdcall func_00166CD0(Object_001E3828 *self)
{
    if (self->device)
        return 0;
    self->device = func_001C3BA1(data_001BC860, self->port, 0, 0);
    if (self->device)
        return initDevice(self);
    return (long)func_00146401() <= 0 ? (long)func_00146401() : (long)((func_00146401() & 0xFFFF) | 0x80070000);
}
