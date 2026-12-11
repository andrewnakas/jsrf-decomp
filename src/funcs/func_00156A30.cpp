// What the device is set up with: whether stencil is requested is at +0x20.
struct Params {
    unsigned long unknown_00[8];
    unsigned long value_20;
};

// The format-support check (0x199A60) and depth-format match check (0x199AE0).
long __stdcall func_00199A60(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                             unsigned long usage, unsigned long resourceType, unsigned long checkFormat);
long __stdcall func_00199AE0(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                             unsigned long renderTargetFormat, unsigned long depthStencilFormat);

// Candidate depth-stencil format tables (without and with stencil).
extern unsigned long data_0022E9B0[1];
extern unsigned long data_0022E9B4[1];

struct Formats_00199A60 {
    static long supported(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                                  unsigned long usage, unsigned long resourceType, unsigned long checkFormat)
    {
        return func_00199A60(adapter, deviceType, adapterFormat, usage, resourceType, checkFormat);
    }

    static long depthMatches(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                                       unsigned long renderTargetFormat, unsigned long depthStencilFormat)
    {
        return func_00199AE0(adapter, deviceType, adapterFormat, renderTargetFormat, depthStencilFormat);
    }
};

// The rendering device wrapper (table 0x1E0F00).
struct Object_001E0F00 {
    unsigned long func_00156A30(const Params *params, unsigned long format, unsigned long *flag);
};

// Picks the first depth-stencil format from data_0022E9B4 (when params->value_20 is set) or data_0022E9B0 that is
// supported and matches render-target `format`. Writes whether params->value_20 was set to `*flag`, or returns -1.
unsigned long Object_001E0F00::func_00156A30(const Params *params, unsigned long format, unsigned long *flag)
{
    unsigned long *list = params->value_20 ? data_0022E9B4 : data_0022E9B0;
    for (unsigned int i = 0; i < 1; i++) {
        if (Formats_00199A60::supported(0, 1, format, 2, 1, list[i]) >= 0 &&
            Formats_00199A60::depthMatches(0, 1, format, format, list[i]) >= 0) {
            if (flag)
                *flag = params->value_20 != 0;
            return list[i];
        }
    }
    return (unsigned long)-1;
}
