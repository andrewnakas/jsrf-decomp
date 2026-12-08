struct SurfaceDesc {
    unsigned long format;
    unsigned long type;
    unsigned long usage;
    unsigned long size;
    unsigned long multisample;
    unsigned long width;
    unsigned long height;
};

struct Rect {
    long left;
    long top;
    long right;
    long bottom;
};

long __stdcall func_0018D0F0(void *renderTarget, void *zStencil);
long __stdcall func_0018E5E0(void *texture, unsigned int level, void **surface);
long __stdcall func_0018E730(void *surface, SurfaceDesc *desc);
unsigned long __stdcall func_00192990(void *object);
int __stdcall func_00182B81(Rect *rect, long left, long top, long right, long bottom);

extern void **data_00264F68;
extern void **data_00264F6C;
extern int data_00264F70;

// The Direct3D device wrapper: table 0x1E0F00.
struct Object_001E0F00 {
    virtual long __stdcall func_0014D340(unsigned long argument1);  // slot 42

    char unknown_04[0x20];
    void *renderTarget;
    void *zStencil;
    unsigned long unknown_2C;
    unsigned long width;
    unsigned long height;
    char unknown_38[0x34];
    unsigned long currentTarget;
    Rect viewport;
};

// Slot 42: switches the render target and viewport to the default back buffer (-1) or to entry argument1 of the
// render-target table at data_00264F68 (with its depth surface from data_00264F6C, falling back to zStencil).
long __stdcall Object_001E0F00::func_0014D340(unsigned long argument1)
{
    long result = 0;
    if (argument1 == (unsigned long)-1) {
        func_0018D0F0(renderTarget, zStencil);
        currentTarget = (unsigned long)-1;
        func_00182B81(&viewport, 0, 0, width, height);
    } else if (argument1 < (unsigned long)data_00264F70) {
        void *surface = 0;
        func_0018E5E0(data_00264F68[argument1], 0, &surface);
        SurfaceDesc desc;
        func_0018E730(surface, &desc);
        void *depth = data_00264F6C[argument1];
        if (!depth)
            depth = zStencil;
        func_0018D0F0(surface, depth);
        func_00192990(surface);
        currentTarget = argument1;
        func_00182B81(&viewport, 0, 0, desc.width, desc.height);
    } else {
        result = 0x80070057;
    }
    return result;
}
