struct Interface_00265110 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual long __stdcall slot23(unsigned long *colors, const unsigned long *vertex, const unsigned long *normal,
                                  const unsigned long *input);
};

extern Interface_00265110 *data_00265110;

// The block handed in (as in func_0015E8D0.cpp); here `pixels` are the vertices and `pitch` their count.
struct Format {
    const void *pixels;
    unsigned long pitch;
    unsigned long format;
    unsigned long rows;
    const void *palette;
    unsigned long paletteSize;
    unsigned long value_18;
};

struct Object_001E1640;

static long func_0015DC20(unsigned long format);
static int func_0015DC70(unsigned long bits, int index);
static void func_0015DCA0(unsigned long period, unsigned long *dst, const unsigned long *src, unsigned long count);

// Sets the colour pair handed to the lighting call.
static inline void SetColors(unsigned long *colors, unsigned long diffuse, unsigned long specular)
{
    colors[0] = diffuse;
    colors[1] = specular;
}

// Rides along: the body of src/funcs/func_0015DCE0.cpp, the only caller. The function below is static, so it needs
// the caller in view.
// Converts the vertices of `source` into `format` at `destination` (`object` is not used), one field at a time:
// position (xyz, xyzw or with a blend weight), normal, diffuse and specular colours (computed by data_00265110's
// slot 23 when bit 0 of `flags` is set) and up to four texture coordinate sets (copied by func_0015DCA0, repeating
// the last source set when the output has more sets). Returns 0x80004001 for an unsupported format pair, 0x8000FFFF
// for an output texture count above four.
long __stdcall func_0015DCE0(Object_001E1640 *object, void *destination, unsigned long format, const Format *source,
                             unsigned long flags)
{
    if (func_0015DC20(format) < 0 || func_0015DC20(source->format) < 0) {
        return 0x80004001;
    }
    unsigned long position = format & 0xE;
    unsigned long textures = format & 0xF00;
    unsigned long light = flags & 1;
    if (light) {
        if (!(format & 0xC0) || !(source->format & 0x10)) {
            return 0x80004001;
        }
    }
    if (flags & 0x200) {
        if (!(format & 0x10) || !(format & 0x40) || !(format & 0x80) || !textures ||
            !(source->format & 0x10) || !(source->format & 0xF00)) {
            return 0x80004001;
        }
    }
    unsigned long *out = (unsigned long *)destination;
    unsigned long *src = (unsigned long *)source->pixels;
    for (unsigned long i = 0; i < source->pitch; i++) {
        unsigned long *vertex = src;
        unsigned long sourcePosition = source->format & 0xE;
        if (position == 2) {
            if (sourcePosition == 2) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                src += 3;
            } else if (sourcePosition == 6) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                src += 4;
            } else {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                src += 5;
            }
            out += 3;
        } else if (position == 6) {
            if (sourcePosition == 2) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                out[3] = 0;
                src += 3;
                out += 4;
            } else if (sourcePosition == 6) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                if (source->format & 0x1000) {
                    if (format & 0x1000) {
                        out[3] = src[3];
                        src += 4;
                        out += 4;
                    } else {
                        out[3] = 0;
                        src += 4;
                        out += 4;
                    }
                } else if (format & 0x1000) {
                    out[3] = 0;
                    src += 4;
                    out += 4;
                } else {
                    out[3] = src[3];
                    src += 4;
                    out += 4;
                }
            } else {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                if (source->format & 0x1000) {
                    if (format & 0x1000) {
                        out[3] = src[4];
                        src += 5;
                        out += 4;
                    } else {
                        out[3] = src[3];
                        src += 5;
                        out += 4;
                    }
                } else if (format & 0x1000) {
                    out[3] = 0;
                    src += 5;
                    out += 4;
                } else {
                    out[3] = src[3];
                    src += 5;
                    out += 4;
                }
            }
        } else {
            if (sourcePosition == 2) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                out[4] = out[3] = 0;
                src += 3;
                out += 5;
            } else if (sourcePosition == 6) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                if (source->format & 0x1000) {
                    if (format & 0x1000) {
                        out[3] = 0;
                        out[4] = src[3];
                        src += 4;
                        out += 5;
                    } else {
                        out[3] = src[3];
                        out[4] = src[3];
                        src += 4;
                        out += 5;
                    }
                } else if (format & 0x1000) {
                    out[3] = src[3];
                    out[4] = 0;
                    src += 4;
                    out += 5;
                } else {
                    out[3] = src[3];
                    out[4] = src[3];
                    src += 4;
                    out += 5;
                }
            } else {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                out[3] = src[3];
                out[4] = src[4];
                src += 5;
                out += 5;
            }
        }
        unsigned long *normalSrc = src;
        unsigned long sourceNormal = source->format & 0x10;
        if (format & 0x10) {
            if (sourceNormal) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                src += 3;
                out += 3;
            } else {
                out[0] = 0;
                out[1] = 0;
                out[2] = 0x3F800000;  // 1.0f
                out += 3;
            }
        } else if (sourceNormal) {
            src += 3;
        }
        if (light) {
            unsigned long colors[2];
            if (source->format & 0xC0) {
                if (source->format & 0x40) {
                    colors[0] = *src;
                    src++;
                    if (source->format & 0x80) {
                        colors[1] = src[1];
                        src++;
                    } else {
                        colors[1] = 0;
                    }
                } else {
                    if (source->format & 0x80) {
                        SetColors(colors, 0xFFFFFFFF, *src);
                        src++;
                    }
                }
                data_00265110->slot23(colors, vertex, normalSrc, colors);
            } else {
                data_00265110->slot23(colors, vertex, normalSrc, 0);
            }
            if (format & 0x40) {
                *out = colors[0];
                out++;
            }
            if (format & 0x80) {
                *out = colors[1];
                out++;
            }
        } else {
            unsigned long sourceDiffuse = source->format & 0x40;
            if (format & 0x40) {
                if (sourceDiffuse) {
                    *out = *src;
                    src++;
                    out++;
                } else {
                    *out = 0xFFFFFFFF;
                    out++;
                }
            } else if (sourceDiffuse) {
                src++;
            }
            unsigned long sourceSpecular = source->format & 0x80;
            if (format & 0x80) {
                if (sourceSpecular) {
                    *out = *src;
                    src++;
                    out++;
                } else {
                    *out = 0;
                    out++;
                }
            } else if (sourceSpecular) {
                src++;
            }
        }
        unsigned long sourceTextures = source->format & 0xF00;
        if (textures == 0) {
            if (sourceTextures == 0x100) {
                src += func_0015DC70(source->format, 0);
            } else if (sourceTextures == 0x200) {
                src += func_0015DC70(source->format, 1) + func_0015DC70(source->format, 0);
            } else if (sourceTextures == 0x300) {
                src += func_0015DC70(source->format, 2) + func_0015DC70(source->format, 1) + func_0015DC70(source->format, 0);
            } else if (sourceTextures == 0x400) {
                src += func_0015DC70(source->format, 3) + func_0015DC70(source->format, 2) + func_0015DC70(source->format, 1) + func_0015DC70(source->format, 0);
            }
        } else if (textures == 0x100) {
            if (sourceTextures == 0) {
                out[0] = out[1] = 0;
                out += 2;
            } else {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                if (sourceTextures == 0x200) {
                    src += func_0015DC70(source->format, 1);
                } else if (sourceTextures == 0x300) {
                    src += func_0015DC70(source->format, 2) + func_0015DC70(source->format, 1);
                } else if (sourceTextures == 0x400) {
                    src += func_0015DC70(source->format, 3) + func_0015DC70(source->format, 2) + func_0015DC70(source->format, 1);
                }
            }
        } else if (textures == 0x200) {
            if (sourceTextures == 0) {
                out[0] = out[1] = 0;
                out[2] = out[3] = 0;
                out += 4;
            } else if (sourceTextures == 0x100) {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 1);
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                if (sourceTextures == 0x300) {
                    src += func_0015DC70(source->format, 2);
                } else if (sourceTextures == 0x400) {
                    src += func_0015DC70(source->format, 3) + func_0015DC70(source->format, 2);
                }
            }
        } else if (textures == 0x300) {
            if (sourceTextures == 0) {
                out[0] = out[1] = 0;
                out[2] = out[3] = 0;
                out[4] = out[5] = 0;
                out += 6;
            } else if (sourceTextures == 0x100) {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 2);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else if (sourceTextures == 0x200) {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 1);
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 2);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 1);
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 2);
                outSize = func_0015DC70(format, 2);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                if (sourceTextures == 0x400) {
                    src += func_0015DC70(source->format, 3);
                }
            }
        } else if (textures == 0x400) {
            if (sourceTextures == 0) {
                // Eight zeros, but the output only advances by six (retail does the same).
                out[0] = out[1] = 0;
                out[2] = out[3] = 0;
                out[4] = out[5] = 0;
                out[6] = out[7] = 0;
                out += 6;
            } else if (sourceTextures == 0x100) {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 2);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 3);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else if (sourceTextures == 0x200) {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 1);
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 2);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 3);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else if (sourceTextures == 0x300) {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 1);
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 2);
                outSize = func_0015DC70(format, 2);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(format, 3);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else {
                unsigned long sourceSize = func_0015DC70(source->format, 0);
                unsigned long outSize = func_0015DC70(format, 0);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 1);
                outSize = func_0015DC70(format, 1);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 2);
                outSize = func_0015DC70(format, 2);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(source->format, 3);
                outSize = func_0015DC70(format, 3);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            }
        } else {
            return 0x8000FFFF;
        }
    }
    return 0;
}

// Rides along: the body of src/funcs/func_0015DC20.cpp. The function is static and this file has its only caller.
// Tells whether a vertex format is one the converter handles: position xyz or xyzw, or 8 in bits 1-3 together with
// 0x1000, and at most four texture coordinate sets. Returns 0, or 0x80004001 when it is not.
static long func_0015DC20(unsigned long format)
{
    switch (format & 0xe) {
    case 2:
    case 6:
        break;
    case 8:
        if (!(format & 0x1000))
            return 0x80004001;
        break;
    default:
        return 0x80004001;
    }
    switch (format & 0xf00) {
    case 0x400:
    case 0x300:
    case 0x200:
    case 0x100:
    case 0:
        return 0;
    }
    return 0x80004001;
}

// Rides along: the body of src/funcs/func_0015DC70.cpp. The function is static and this file has its only caller.
// Reads the 2-bit field `index` of a packed word (bits 16 + 2 * index) and maps it to a count:
// 1 -> 3, 2 -> 4, 3 -> 1, 0 -> 2.
static int func_0015DC70(unsigned long bits, int index)
{
    switch ((bits >> (index * 2 + 16)) & 3) {
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 1;
    }
    return 2;
}

// Fills `count` dwords of `dst` from `src`, repeating the first `period` source dwords when count >= period.
// Static with one caller: the compiler passes `dst` in edi, `src` in ebx and `count` in eax, as retail does.
static void func_0015DCA0(unsigned long period, unsigned long *dst, const unsigned long *src, unsigned long count)
{
    unsigned long i;

    if (count >= period) {
        for (i = 0; i < count; i++) {
            dst[i] = src[i % period];
        }
    } else {
        for (i = 0; i < count; i++) {
            dst[i] = src[i];
        }
    }
}
