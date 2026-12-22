struct Object_001E1640;

struct Format {
    const void *pixels;
    unsigned long pitch;
    unsigned long format;
    unsigned long rows;
    const void *palette;
    unsigned long paletteSize;
    unsigned long value_18;
};

// The two blend weights that follow a position in the widest vertex form.
struct Weights_0015D450 {
    float weight[2];
};

static inline unsigned long TexCoordCount(unsigned long format, unsigned int stage)
{
    switch ((format >> (16 + stage * 2)) & 3) {
    case 3:
        return 1;
    case 1:
        return 3;
    case 2:
        return 4;
    default:
        return 2;
    }
}

// Builds extruded outline/shell vertices in `destination` (in FVF `format`) from `picture->pixels`, offsetting each
// vertex position along its normal by `scale`, setting vertex diffuse colour to `color`, and adapting blend weights.
long __stdcall func_0015D450(Object_001E1640 *object, void *destination, unsigned long format, const Format *picture,
                             unsigned long color, float scale)
{
    const float *src = (const float *)picture->pixels;
    float *dst = (float *)destination;

    for (unsigned long i = 0; i < picture->pitch; i++) {
        unsigned long dstPos = format & 0xe;
        unsigned long srcPos = picture->format & 0xe;
        if (dstPos == 2) {
            if (srcPos == 2) {
                dst[0] = scale * src[3] + src[0];
                dst[1] = scale * src[4] + src[1];
                dst[2] = scale * src[5] + src[2];
                src += 3;
                dst += 3;
            } else if (srcPos == 6) {
                dst[0] = scale * src[4] + src[0];
                dst[1] = scale * src[5] + src[1];
                dst[2] = scale * src[6] + src[2];
                src += 4;
                dst += 3;
            } else {
                dst[0] = scale * src[5] + src[0];
                dst[1] = scale * src[6] + src[1];
                dst[2] = scale * src[7] + src[2];
                src += 5;
                dst += 3;
            }
        } else if (dstPos == 6) {
            if (srcPos == 2) {
                dst[0] = scale * src[3] + src[0];
                dst[1] = scale * src[4] + src[1];
                dst[2] = scale * src[5] + src[2];
                dst[3] = 0.0f;
                src += 3;
                dst += 4;
            } else if (srcPos == 6) {
                dst[0] = scale * src[4] + src[0];
                dst[1] = scale * src[5] + src[1];
                dst[2] = scale * src[6] + src[2];
                if (picture->format & 0x1000) {
                    if (format & 0x1000)
                        dst[3] = src[3];
                    else
                        dst[3] = 0.0f;
                } else {
                    if (format & 0x1000)
                        dst[3] = 0.0f;
                    else
                        dst[3] = src[3];
                }
                src += 4;
                dst += 4;
            } else {
                dst[0] = scale * src[5] + src[0];
                dst[1] = scale * src[6] + src[1];
                dst[2] = scale * src[7] + src[2];
                if (picture->format & 0x1000) {
                    if (format & 0x1000)
                        dst[3] = src[4];
                    else
                        dst[3] = src[3];
                } else {
                    if (format & 0x1000)
                        dst[3] = 0.0f;
                    else
                        dst[3] = src[3];
                }
                src += 5;
                dst += 4;
            }
        } else {
            if (srcPos == 2) {
                dst[0] = scale * src[3] + src[0];
                dst[1] = scale * src[4] + src[1];
                dst[2] = scale * src[5] + src[2];
                Weights_0015D450 none;
                for (int k = 0; k < 2; k++)
                    none.weight[k] = 0.0f;
                *(Weights_0015D450 *)(dst + 3) = none;
                src += 3;
                dst += 5;
            } else if (srcPos == 6) {
                dst[0] = scale * src[4] + src[0];
                dst[1] = scale * src[5] + src[1];
                dst[2] = scale * src[6] + src[2];
                if (picture->format & 0x1000) {
                    if (format & 0x1000) {
                        dst[3] = 0.0f;
                        dst[4] = src[3];
                    } else {
                        dst[3] = src[3];
                        dst[4] = src[3];
                    }
                } else {
                    if (format & 0x1000) {
                        dst[3] = src[3];
                        dst[4] = 0.0f;
                    } else {
                        dst[3] = src[3];
                        dst[4] = src[3];
                    }
                }
                src += 4;
                dst += 5;
            } else {
                dst[0] = scale * src[5] + src[0];
                dst[1] = scale * src[6] + src[1];
                dst[2] = scale * src[7] + src[2];
                dst[3] = src[3];
                dst[4] = src[4];
                src += 5;
                dst += 5;
            }
        }

        *(unsigned long *)dst = color;
        dst++;

        unsigned long fvf = picture->format;
        if (fvf & 0x10)
            src += 3;
        if (fvf & 0x40)
            src += 1;
        if (fvf & 0x80)
            src += 1;

        unsigned long texCount = fvf & 0xf00;
        if (texCount == 0x100) {
            src += TexCoordCount(fvf, 0);
        } else if (texCount == 0x200) {
            src += TexCoordCount(fvf, 0);
            src += TexCoordCount(fvf, 1);
        } else if (texCount == 0x300) {
            src += TexCoordCount(fvf, 0);
            src += TexCoordCount(fvf, 1);
            src += TexCoordCount(fvf, 2);
        } else if (texCount == 0x400) {
            src += TexCoordCount(fvf, 0);
            src += TexCoordCount(fvf, 1);
            src += TexCoordCount(fvf, 2);
            src += TexCoordCount(fvf, 3);
        }
    }

    return 0;
}
