/* fuzzy: 26.5 */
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

long __fastcall func_0015DC20(unsigned long format);
int __fastcall func_0015DC70(int index, unsigned long bits);
void func_0015DCA0(unsigned long period, unsigned long *dst, const unsigned long *src, unsigned long count);

// Converts the vertices of `source` into `format` at `destination` (`object` is not used), one field at a time: position (xyz, xyzw or with a
// blend weight), normal, diffuse and specular colours (computed by data_00265110's slot 23 when bit 0 of
// `flags` is set) and up to four texture coordinate sets (copied by func_0015DCA0, repeating the last source
// set when the output has more sets). Returns 0x80004001 for an unsupported format pair, 0x8000FFFF for an
// output texture count above four.
// Retail calls func_0015DC70 with `bits` in eax and func_0015DCA0 with dst/src/count in edi/ebx/eax (custom
// conventions from link-time code generation); here they are called with their declared ordinary parameters.
long __stdcall func_0015DCE0(Object_001E1640 *object, void *destination, unsigned long format, const Format *source,
                             unsigned long flags)
{
    unsigned long *out = (unsigned long *)destination;
    unsigned long position = format & 0xE;
    unsigned long textures;
    unsigned long normal;
    unsigned long light;
    unsigned long colors[2];
    unsigned long i;
    unsigned long *src;
    unsigned long *vertex;
    unsigned long *normalSrc;
    unsigned long sourceTextures;
    unsigned long sourcePosition;
    unsigned long sourceSize;
    unsigned long outSize;
    unsigned long *setSrc;

    switch (position) {
    case 2:
    case 6:
        break;
    case 8:
        if (format & 0x1000) {
            break;
        }
        return 0x80004001;
    default:
        return 0x80004001;
    }
    textures = format & 0xF00;
    switch (textures) {
    case 0:
    case 0x100:
    case 0x200:
    case 0x300:
    case 0x400:
        break;
    default:
        return 0x80004001;
    }
    if (func_0015DC20(source->format) < 0) {
        return 0x80004001;
    }
    light = flags & 1;
    if (light && (!(format & 0xC0) || !(source->format & 0x10))) {
        return 0x80004001;
    }
    if (flags & 0x200) {
        if (!(format & 0x10) || !(format & 0x40) || !(format & 0x80) || textures == 0 ||
            !(source->format & 0x10) || !(source->format & 0xF00)) {
            return 0x80004001;
        }
    }

    src = (unsigned long *)source->pixels;
    normal = format & 0x10;
    for (i = 0; i < source->pitch; i++) {
        vertex = src;

        // Position.
        sourcePosition = source->format & 0xE;
        if (position == 2) {
            out[0] = src[0];
            out[1] = src[1];
            out[2] = src[2];
            if (sourcePosition == 2) {
                src += 3;
            } else if (sourcePosition == 6) {
                src += 4;
            } else {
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
            } else if (sourcePosition == 6) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                if (source->format & 0x1000) {
                    if (format & 0x1000) {
                        out[3] = src[3];
                    } else {
                        out[3] = 0;
                    }
                } else if (format & 0x1000) {
                    out[3] = 0;
                } else {
                    out[3] = src[3];
                }
                src += 4;
            } else {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                if (source->format & 0x1000) {
                    if (format & 0x1000) {
                        out[3] = src[4];
                    } else {
                        out[3] = src[3];
                    }
                } else if (format & 0x1000) {
                    out[3] = 0;
                } else {
                    out[3] = src[3];
                }
                src += 5;
            }
            out += 4;
        } else {
            if (sourcePosition == 2) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                out[3] = 0;
                out[4] = 0;
                src += 3;
            } else if (sourcePosition == 6) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                if (source->format & 0x1000) {
                    if (format & 0x1000) {
                        out[3] = 0;
                        out[4] = src[3];
                    } else {
                        out[3] = src[3];
                        out[4] = src[3];
                    }
                } else if (format & 0x1000) {
                    out[3] = src[3];
                    out[4] = 0;
                } else {
                    out[3] = src[3];
                    out[4] = src[3];
                }
                src += 4;
            } else {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                out[3] = src[3];
                out[4] = src[4];
                src += 5;
            }
            out += 5;
        }

        // Normal.
        normalSrc = src;
        if (normal) {
            if (source->format & 0x10) {
                out[0] = src[0];
                out[1] = src[1];
                out[2] = src[2];
                src += 3;
            } else {
                out[0] = 0;
                out[1] = 0;
                out[2] = 0x3F800000;  // 1.0f
            }
            out += 3;
        } else if (source->format & 0x10) {
            src += 3;
        }

        // Diffuse and specular.
        if (light) {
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
                        colors[0] = 0xFFFFFFFF;
                        colors[1] = *src;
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
            if (format & 0x40) {
                if (source->format & 0x40) {
                    *out = *src;
                    src++;
                } else {
                    *out = 0xFFFFFFFF;
                }
                out++;
            } else if (source->format & 0x40) {
                src++;
            }
            if (format & 0x80) {
                if (source->format & 0x80) {
                    *out = *src;
                    src++;
                } else {
                    *out = 0;
                }
                out++;
            } else if (source->format & 0x80) {
                src++;
            }
        }

        // Texture coordinates.
        sourceTextures = source->format & 0xF00;
        if (textures == 0) {
            if (sourceTextures == 0x100) {
                src += func_0015DC70(0, source->format);
            } else if (sourceTextures == 0x200) {
                src += func_0015DC70(1, source->format) + func_0015DC70(0, source->format);
            } else if (sourceTextures == 0x300) {
                src += func_0015DC70(2, source->format) + func_0015DC70(1, source->format) +
                       func_0015DC70(0, source->format);
            } else if (sourceTextures == 0x400) {
                src += func_0015DC70(3, source->format) + func_0015DC70(2, source->format) +
                       func_0015DC70(1, source->format) + func_0015DC70(0, source->format);
            }
        } else if (textures == 0x100) {
            if (sourceTextures == 0) {
                out[1] = out[0] = 0;
                out += 2;
            } else {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
                if (sourceTextures == 0x200) {
                    src += func_0015DC70(1, source->format);
                } else if (sourceTextures == 0x300) {
                    src += func_0015DC70(2, source->format) + func_0015DC70(1, source->format);
                } else if (sourceTextures == 0x400) {
                    src += func_0015DC70(3, source->format) + func_0015DC70(2, source->format) +
                           func_0015DC70(1, source->format);
                }
            }
        } else if (textures == 0x200) {
            if (sourceTextures == 0) {
                out[1] = out[0] = 0;
                out[3] = out[2] = 0;
                out += 4;
            } else if (sourceTextures == 0x100) {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                setSrc = src + sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(1, source->format);
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                src = setSrc + sourceSize;
                if (sourceTextures == 0x300) {
                    src += func_0015DC70(2, source->format);
                } else if (sourceTextures == 0x400) {
                    src += func_0015DC70(3, source->format) + func_0015DC70(2, source->format);
                }
            }
        } else if (textures == 0x300) {
            if (sourceTextures == 0) {
                out[1] = out[0] = 0;
                out[3] = out[2] = 0;
                out[5] = out[4] = 0;
                out += 6;
            } else if (sourceTextures == 0x100) {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(2, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else if (sourceTextures == 0x200) {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                setSrc = src + sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(1, source->format);
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                outSize = func_0015DC70(2, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                src = setSrc + sourceSize;
                out += outSize;
            } else {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                setSrc = src + sourceSize;
                sourceSize = func_0015DC70(1, source->format);
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                setSrc += sourceSize;
                sourceSize = func_0015DC70(2, source->format);
                outSize = func_0015DC70(2, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                src = setSrc + sourceSize;
                out += outSize;
                if (sourceTextures == 0x400) {
                    src += func_0015DC70(3, source->format);
                }
            }
        } else if (textures == 0x400) {
            if (sourceTextures == 0) {
                // Eight zeros, but the output only advances by six (retail does the same).
                out[1] = out[0] = 0;
                out[3] = out[2] = 0;
                out[5] = out[4] = 0;
                out[7] = out[6] = 0;
                out += 6;
            } else if (sourceTextures == 0x100) {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(2, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                outSize = func_0015DC70(3, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                src += sourceSize;
                out += outSize;
            } else if (sourceTextures == 0x200) {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                setSrc = src + sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(1, source->format);
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                outSize = func_0015DC70(2, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                outSize = func_0015DC70(3, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                src = setSrc + sourceSize;
                out += outSize;
            } else if (sourceTextures == 0x300) {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                setSrc = src + sourceSize;
                out += outSize;
                sourceSize = func_0015DC70(1, source->format);
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                setSrc += sourceSize;
                sourceSize = func_0015DC70(2, source->format);
                outSize = func_0015DC70(2, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                outSize = func_0015DC70(3, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                src = setSrc + sourceSize;
                out += outSize;
            } else {
                sourceSize = func_0015DC70(0, source->format);
                outSize = func_0015DC70(0, format);
                func_0015DCA0(sourceSize, out, src, outSize);
                out += outSize;
                setSrc = src + sourceSize;
                sourceSize = func_0015DC70(1, source->format);
                outSize = func_0015DC70(1, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                setSrc += sourceSize;
                sourceSize = func_0015DC70(2, source->format);
                outSize = func_0015DC70(2, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                out += outSize;
                setSrc += sourceSize;
                sourceSize = func_0015DC70(3, source->format);
                outSize = func_0015DC70(3, format);
                func_0015DCA0(sourceSize, out, setSrc, outSize);
                src = setSrc + sourceSize;
                out += outSize;
            }
        } else {
            return 0x8000FFFF;
        }
    }
    return 0;
}
