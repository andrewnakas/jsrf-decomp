struct Vector3 {
    float x;
    float y;
    float z;
};

struct Format {
    const void *pixels;
    unsigned long pitch;
    unsigned long format;
    unsigned long rows;
    const void *palette;
    unsigned long paletteSize;
    unsigned long value_18;
};

struct Image {
    virtual long __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual unsigned long __stdcall slot3(unsigned long kind);
    virtual long __stdcall slot4(void **bits, unsigned long flags);
    virtual void __stdcall slot5();
};

struct Object_001E1640;

void __fastcall func_0014C4C0(Vector3 *destination, const Vector3 *first, const Vector3 *second);
float __cdecl func_00186A90(float value);
void __fastcall func_0014C370(Vector3 *destination, const Vector3 *source, float scale);
void __fastcall func_0014C410(Vector3 *destination, const Vector3 *source);
void __fastcall func_0014C300(Vector3 *destination, const Vector3 *first, const Vector3 *second);
unsigned int __cdecl func_0014C690(float value);

// Computes per-vertex tangent and bitangent vectors from `picture`'s triangle strip (value_18 == 1) or triangle list,
// normalises and biases each into 0x00RRGGBB, and writes them to `image`'s locked vertex diffuse and specular fields.
long __stdcall func_0015EB70(Object_001E1640 *object, Image *image, unsigned long format, const Format *picture)
{
    if (image && picture->pixels && picture->palette) {
        void *locked = 0;
        long result = image->slot4(&locked, 0);
        if (result < 0)
            return result;
        unsigned long dstStride = image->slot3(2);

        unsigned long srcUvOffset;
        switch (picture->format & 0xe) {
        case 2:
            srcUvOffset = 3;
            break;
        case 6:
            srcUvOffset = 4;
            break;
        default:
            srcUvOffset = 5;
            break;
        }
        if (picture->format & 0x10)
            srcUvOffset += 3;
        if (picture->format & 0x40)
            srcUvOffset += 1;
        if (picture->format & 0x80)
            srcUvOffset += 1;

        unsigned long dstColorOffset;
        switch (format & 0xe) {
        case 2:
            dstColorOffset = 3;
            break;
        case 6:
            dstColorOffset = 4;
            break;
        default:
            dstColorOffset = 5;
            break;
        }
        if (format & 0x10)
            dstColorOffset += 3;

        for (unsigned long v = 0; v < picture->pitch; v++) {
            float tangent[4];
            float bitangent[4];
            // Integer zeros: retail stores them from esi, which holds 0 from the entry (0x0015EB79, 0x0015EC55); 0.0f
            // stores constants instead.
            ((int *)tangent)[0] = 0;
            ((int *)tangent)[1] = 0;
            ((int *)tangent)[2] = 0;
            ((int *)bitangent)[0] = 0;
            ((int *)bitangent)[1] = 0;
            ((int *)bitangent)[2] = 0;
            if (picture->value_18 == 1) {
                for (unsigned long i = 0; i < picture->paletteSize - 2; i++) {
                    const unsigned short *idx = (const unsigned short *)picture->palette + i;
                    const float *v0;
                    const float *v1;
                    const float *v2;
                    if (idx[0] == v) {
                        v0 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[0]);
                        v1 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[1]);
                        v2 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[2]);
                    } else if (idx[1] == v) {
                        v0 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[1]);
                        v1 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[2]);
                        v2 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[0]);
                    } else if (idx[2] == v) {
                        v0 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[2]);
                        v1 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[0]);
                        v2 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[1]);
                    } else {
                        continue;
                    }
                    if (v0 != v1 && v1 != v2 && v2 != v0) {
                        float edge[4];
                        if (v1[srcUvOffset] - v0[srcUvOffset] != 0.0f) {
                            func_0014C4C0((Vector3 *)edge, (const Vector3 *)v1, (const Vector3 *)v0);
                            func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                          func_00186A90(v1[srcUvOffset] - v0[srcUvOffset]));
                        } else {
                            func_0014C4C0((Vector3 *)edge, (const Vector3 *)v2, (const Vector3 *)v0);
                            func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                          func_00186A90(v2[srcUvOffset] - v0[srcUvOffset]));
                        }
                        func_0014C410((Vector3 *)edge, (const Vector3 *)edge);
                        func_0014C300((Vector3 *)tangent, (const Vector3 *)tangent, (const Vector3 *)edge);

                        if (v1[srcUvOffset + 1] - v0[srcUvOffset + 1] != 0.0f) {
                            func_0014C4C0((Vector3 *)edge, (const Vector3 *)v1, (const Vector3 *)v0);
                            func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                          func_00186A90(v1[srcUvOffset + 1] - v0[srcUvOffset + 1]));
                        } else {
                            func_0014C4C0((Vector3 *)edge, (const Vector3 *)v2, (const Vector3 *)v0);
                            func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                          func_00186A90(v2[srcUvOffset + 1] - v0[srcUvOffset + 1]));
                        }
                        func_0014C410((Vector3 *)edge, (const Vector3 *)edge);
                        func_0014C300((Vector3 *)bitangent, (const Vector3 *)bitangent, (const Vector3 *)edge);
                    }
                }
            } else {
                for (unsigned long i = 0; i < picture->paletteSize; i += 3) {
                    const unsigned short *idx = (const unsigned short *)picture->palette + i;
                    const float *v0;
                    const float *v1;
                    const float *v2;
                    if (idx[0] == v) {
                        v0 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[0]);
                        v1 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[1]);
                        v2 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[2]);
                    } else if (idx[1] == v) {
                        v0 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[1]);
                        v1 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[2]);
                        v2 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[0]);
                    } else if (idx[2] == v) {
                        v0 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[2]);
                        v1 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[0]);
                        v2 = (const float *)((const unsigned char *)picture->pixels + picture->rows * idx[1]);
                    } else {
                        continue;
                    }
                    float edge[4];
                    if (v1[srcUvOffset] - v0[srcUvOffset] != 0.0f) {
                        func_0014C4C0((Vector3 *)edge, (const Vector3 *)v1, (const Vector3 *)v0);
                        func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                      func_00186A90(v1[srcUvOffset] - v0[srcUvOffset]));
                    } else {
                        func_0014C4C0((Vector3 *)edge, (const Vector3 *)v2, (const Vector3 *)v0);
                        func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                      func_00186A90(v2[srcUvOffset] - v0[srcUvOffset]));
                    }
                    func_0014C410((Vector3 *)edge, (const Vector3 *)edge);
                    func_0014C300((Vector3 *)tangent, (const Vector3 *)tangent, (const Vector3 *)edge);

                    if (v1[srcUvOffset + 1] - v0[srcUvOffset + 1] != 0.0f) {
                        func_0014C4C0((Vector3 *)edge, (const Vector3 *)v1, (const Vector3 *)v0);
                        func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                      func_00186A90(v1[srcUvOffset + 1] - v0[srcUvOffset + 1]));
                    } else {
                        func_0014C4C0((Vector3 *)edge, (const Vector3 *)v2, (const Vector3 *)v0);
                        func_0014C370((Vector3 *)edge, (const Vector3 *)edge,
                                      func_00186A90(v2[srcUvOffset + 1] - v0[srcUvOffset + 1]));
                    }
                    func_0014C410((Vector3 *)edge, (const Vector3 *)edge);
                    func_0014C300((Vector3 *)bitangent, (const Vector3 *)bitangent, (const Vector3 *)edge);
                }
            }

            unsigned long *outColors = (unsigned long *)((float *)locked + dstColorOffset);
            func_0014C410((Vector3 *)tangent, (const Vector3 *)tangent);
            unsigned int tx = func_0014C690(tangent[0] * 127.0f) + 0x80;
            unsigned int ty = func_0014C690(tangent[1] * 127.0f) + 0x80;
            unsigned int tz = func_0014C690(tangent[2] * 127.0f) + 0x80;
            outColors[0] = ((tx << 8) | ty) << 8 | tz;

            func_0014C410((Vector3 *)bitangent, (const Vector3 *)bitangent);
            unsigned int bx = func_0014C690(bitangent[0] * 127.0f) + 0x80;
            unsigned int by = func_0014C690(bitangent[1] * 127.0f) + 0x80;
            unsigned int bz = func_0014C690(bitangent[2] * 127.0f) + 0x80;
            outColors[1] = ((bx << 8) | by) << 8 | bz;

            locked = (unsigned char *)locked + dstStride;
        }

        image->slot5();
        return result;
    }
    return 1;
}
