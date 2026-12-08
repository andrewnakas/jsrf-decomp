extern "C" void *memset(void *to, int value, unsigned int size);

struct Port_0005F250 {
    char unknown_00[0x20];
    int handle;
    char unknown_24[0x8c];
};

struct Info_0005F590 {
    char unknown_00[0xc];
    Port_0005F250 *port;
    char unknown_10[0xc];
};

struct Device_00067220 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9();
    virtual long __stdcall slot10();
    virtual long __stdcall slot11();
    virtual long __stdcall slot12();
    virtual long __stdcall slot13();
    virtual long __stdcall slot14(Info_0005F590 *info);
};

struct Interface_00251D64 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(int *a, int *b);
    virtual long __stdcall slot6(int type, int index, Device_00067220 **out);
};

extern Interface_00251D64 *data_00251D64;
extern int data_00251DD8;

struct Object_00067030 {
    void func_00067220(int port, int index, Device_00067220 *device);
};

extern Object_00067030 data_00251F2C;

struct Context_00251D7C {
    virtual ~Context_00251D7C();

    void *unknown_004;
    void *unknown_008;
    int unknown_00c;
    int unknown_010;
    Port_0005F250 ports[4];
    unsigned long devices;

    long func_0005F250();
    void func_0005F590();
};

// Polls input interface data_00251D64: on success clears ports and enumerates connected devices into ports[0..3]
// and data_00251F2C; otherwise releases data_00251D64, reinitializes via func_0005F250, and sets data_00251DD8 = 1.
void Context_00251D7C::func_0005F590()
{
    data_00251DD8 = 0;
    if (data_00251D64 != 0) {
        long result = data_00251D64->slot5(&unknown_00c, &unknown_010);
        if (result == 0) {
            memset(ports, 0, sizeof(ports));
            int count = 0;
            for (unsigned int i = 0; i < 4; i++) {
                ports[i].handle = -1;
                if (devices & (1 << i)) {
                    Device_00067220 *device;
                    result = data_00251D64->slot6(4, (unsigned char)count, &device);
                    if (result >= 0) {
                        Info_0005F590 info;
                        result = device->slot14(&info);
                        if (result >= 0) {
                            ports[i] = *info.port;
                        }
                        data_00251F2C.func_00067220(i, count, device);
                        if (device) {
                            device->slot2();
                            device = 0;
                        }
                    }
                    count++;
                }
            }
            return;
        }
        if (data_00251D64 != 0) {
            data_00251D64->slot2();
            data_00251D64 = 0;
        }
    }
    func_0005F250();
    data_00251DD8 = 1;
}
