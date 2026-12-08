long __stdcall func_00199B70(const unsigned long *data, void **result);
void *__stdcall func_001455A3(const char *path, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *templateFile);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_0014A83E(unsigned long flags, unsigned long bytes);
unsigned long __cdecl func_00024340(void *file, void *buffer, unsigned long size);
int __stdcall func_0014A85B(void *memory);
int __stdcall func_00146310(void *file);
int __stdcall func_00145585(void *handle);

struct Object_001E0F00 {
    long func_00154EE0(void *object);
};

extern Object_001E0F00 *data_002650D8;

// A class whose table is at 0x1E1328 (6 slots; Release 0x153850, created by 0x1539B0).
struct Object_001E1328 {
    virtual void __stdcall slot0();

    long func_00153800(void **out, const unsigned long *data);
    long func_00153890(unsigned long source, unsigned long mode);

    void *handle;

    inline long ParseShader(void **out, const unsigned long *data)
    {
        long result = 0x80070057;
        if (data) {
            void *object = 0;
            if (data[0] != 0x30425350)
                return 0x80004005;
            func_00199B70(data + 1, &object);
            result = 0;
            *out = object;
        }
        return result;
    }
};

// Loads a pixel shader binary ("PSB0") from memory (mode 1) or from a file path (mode 2), stores the handle, and
// registers the shader object with data_002650D8->func_00154EE0.
long Object_001E1328::func_00153890(unsigned long source, unsigned long mode)
{
    long hr;
    if (mode == 1) {
        void *shader = 0;
        hr = ParseShader(&shader, (const unsigned long *)source);
        if (hr >= 0)
            handle = shader;
    } else if (mode == 2) {
        void *file = func_001455A3((const char *)source, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void *)-1) {
            unsigned long size = func_001463C6(file, 0);
            void *buf = func_0014A83E(0x40, size);
            if (buf) {
                func_00024340(file, buf, size);
                void *shader = 0;
                hr = func_00153800(&shader, (const unsigned long *)buf);
                if (hr >= 0)
                    handle = shader;
                func_0014A85B(buf);
            } else {
                hr = 0x8007000e;
            }
            func_00146310(file);
            func_00145585(file);
        } else {
            hr = 0x80004005;
        }
    } else {
        hr = 0x80004001;
    }
    if (hr >= 0)
        data_002650D8->func_00154EE0(this);
    return hr;
}
