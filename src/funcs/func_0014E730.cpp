/* const: 0x1c0300 */
/* const: 0x40000 */
/* const: 0x80000 */
/* const: 0x100000 */
/* const: 0x20000 */
/* const: 0x10000 */
extern unsigned char data_00264F50[];

// A pair of format codes: a format and the one used in its place.
struct FormatPair {
    unsigned long from;
    unsigned long to;
};

extern FormatPair data_0022E60C[7];

// A texture description: its data, the size (width in the low 16 bits, height or depth in the high 16 bits),
// the format word (the format index in the low four bits, the usage flags above it) and the number of mip levels.
struct TextureDesc {
    void *data;
    union {
        unsigned long size;
        struct {
            unsigned short width;
            unsigned short height;
        };
    };
    unsigned long format;
    unsigned long levels;
};

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual void __stdcall slot0();

    unsigned long unknown_04[37];
    void *value_98;
    void *value_9C;

    long func_0014E730(unsigned long unused, const TextureDesc *desc, unsigned long *first, unsigned long *second);
};

// Checks a texture description (power-of-two sizes, a format and usage the device supports) and picks the two
// format codes to create it with. Returns 0x80070057 when the description cannot be used.
long Object_001E0F00::func_0014E730(unsigned long unused, const TextureDesc *desc, unsigned long *first,
                                     unsigned long *second)
{
    unsigned long width = desc->size & 0xFFFF;
    if (width & (width - 1))
        return 0x80070057;
    unsigned long height = desc->height;
    if (height && (height & (height - 1))) {
        return 0x80070057;
    } else {
        unsigned long format = desc->format & 0xf;
        switch (format) {
        case 1:
            if (!data_00264F50[1])
                return 0x80070057;
            *first = 3;
            *second = 3;
            break;
        case 2:
            if (!data_00264F50[2])
                return 0x80070057;
            *first = 5;
            *second = 5;
            break;
        case 3:
            if (!data_00264F50[3])
                return 0x80070057;
            *first = 2;
            *second = 2;
            break;
        case 4:
            if (!data_00264F50[4])
                return 0x80070057;
            *first = 4;
            *second = 4;
            break;
        case 5:
            if (!data_00264F50[5])
                return 0x80070057;
            *first = 7;
            *second = 7;
            break;
        case 6:
            if (!data_00264F50[6])
                return 0x80070057;
            *first = 6;
            *second = 6;
            break;
        case 15:
            if (!data_00264F50[15])
                return 0x80070057;
            *first = 0;
            *second = 0;
            break;
        default:
            *first = 0xffffffff;
            *second = 0xffffffff;
            break;
        }

        unsigned long usage = desc->format & 0xffff00;
        if (usage & 0x1c0300) {
            if (usage & 0x100) {
                if (format == 4 || format == 6) {
                    if (!data_00264F50[8])
                        return 0x80070057;
                    *second = 0xe;
                } else {
                    if (!data_00264F50[7])
                        return 0x80070057;
                    *second = 0xc;
                }
            } else {
                if (format != 4 && format != 6)
                    return 0x80070057;
                if (usage & 0x200) {
                    if (!data_00264F50[8])
                        return 0x80070057;
                    *second = 0xe;
                } else if (usage & 0x40000) {
                    if (!data_00264F50[9])
                        return 0x80070057;
                    *second = 0xe;
                } else if (usage & 0x80000) {
                    if (!data_00264F50[10])
                        return 0x80070057;
                    *second = 0xf;
                } else if (usage & 0x100000) {
                    if (!data_00264F50[11])
                        return 0x80070057;
                    *second = 0xf;
                }
            }
        }

        if (usage & 0x4000) {
            if (!value_98)
                return 0x80070057;
            if (!data_00264F50[12] && !data_00264F50[13])
                return 0x80070057;
            if (data_00264F50[12]) {
                *first = 0x28;
                *second = 0x28;
            } else {
                *first = 0x27;
                *second = 0x27;
            }
        }
        if (usage & 0x8000) {
            if (!value_9C)
                return 0x80070057;
        }

        if (usage & 0x20000) {
            for (unsigned long i = 0; i < 7; i++) {
                if (*second == data_0022E60C[i].from) {
                    *second = data_0022E60C[i].to;
                    break;
                }
            }
        }
        if (!(desc->format & 0x10000)) {
            for (unsigned long i = 0; i < 7; i++) {
                if (*first == data_0022E60C[i].from) {
                    *first = data_0022E60C[i].to;
                    break;
                }
            }
        }
        return 0;
    }
}
