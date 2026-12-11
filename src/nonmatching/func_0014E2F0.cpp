/* fuzzy: 97.8 */
// The empty helper base at +4 of the engine's objects.
struct Stats {
    unsigned int func_001563A0(unsigned long fvf);
};

void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *templateFile);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_0014A83E(unsigned long flags, unsigned long size);
int __stdcall func_0014A85B(void *handle);
unsigned long func_00024340(void *file, void *buffer, unsigned long size);
int __stdcall func_00146310(void *handle);
int __stdcall func_00145585(void *handle);

// The Direct3D device wrapper (table 0x1E0F00).
struct Object_001E0F00 {
    long func_00154EE0(void *resource);
};

extern Object_001E0F00 *data_002650D8;

// A class whose table is at 0x1E1220 (6 slots; created by 0x14E430).
struct Object_001E1220 : Stats {
    virtual void slot0();

    long func_0014E240(unsigned long *out, const unsigned long *function);
    long func_0014E2F0(unsigned long format, const unsigned long *function, unsigned long flags);

    unsigned long shader;
    unsigned long format;
    unsigned long stride;
    unsigned long streams;
};

// Sets up a vertex shader from memory (flags == 1) or from a file path (flags == 2), recording its format,
// vertex stride and stream count, and registers the object on the device's list.
long Object_001E1220::func_0014E2F0(unsigned long format, const unsigned long *function, unsigned long flags)
{
    this->format = format;
    if (format & 0xFFFF0000)
        stride = 0;
    else
        stride = func_001563A0(format);
    streams = 1;
    if (flags & 0xF00) {
        streams = (flags >> 8) & 0xF;
        flags &= ~0xF00;
    }
    long result;
    if (flags == 1) {
        unsigned long out = this->format;
        result = func_0014E240(&out, function);
        if (result >= 0)
            shader = out;
    } else if (flags == 2) {
        void *file = func_001455A3((const char *)function, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void *)-1) {
            unsigned long size = func_001463C6(file, 0);
            void *buffer = func_0014A83E(0x40, size);
            if (buffer) {
                func_00024340(file, buffer, size);
                unsigned long out = this->format;
                result = func_0014E240(&out, (const unsigned long *)buffer);
                if (result >= 0)
                    shader = out;
                func_0014A85B(buffer);
            } else {
                result = 0x8007000E;
            }
            func_00146310(file);
            func_00145585(file);
        } else {
            result = 0x80004005;
        }
    } else {
        return 0x80004001;
    }
    if (result >= 0)
        data_002650D8->func_00154EE0(this);
    return result;
}
