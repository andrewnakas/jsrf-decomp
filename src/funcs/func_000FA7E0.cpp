extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
extern "C" unsigned int strlen(const char *str);

struct Line_000FA780 {
    int type;
    int param1;
    int param2;
    unsigned int count;
    const char *text;
};

extern Line_000FA780 *data_00258898;

struct Object_000FAB60 {
    int func_000FA7E0(int index);
};

// Strips $-escape codes except $p/$P from data_00258898[index].text (for types 2 and 3) and returns 1 if $p/$P falls
// in the first half of the resulting string, 2 if in the second half, or 0 if absent or ineligible.
int Object_000FAB60::func_000FA7E0(int index)
{
    char buffer[256];
    int result = 0;
    int pos = -1;
    Line_000FA780 *line = &data_00258898[index];
    if (line->text != 0) {
        if (line->type == 2 || line->type == 3) {
            const char *src = line->text;
            char *dst = buffer;
            if (*src != '\0') {
                int outLen = 0;
                do {
                    if (*src == '$') {
                        if (src[1] == 'p' || src[1] == 'P') {
                            memcpy(dst, src, 2);
                            pos = outLen;
                            dst += 2;
                            outLen += 2;
                            src += 2;
                        } else {
                            src += 2;
                        }
                    } else {
                        *dst = *src;
                        dst++;
                        outLen++;
                        src++;
                    }
                } while (*src != '\0');
            }
            *dst = '\0';
            int len = strlen(buffer);
            if (pos >= 0) {
                result = (pos < len / 2) ? 1 : 2;
            } else {
                result = 0;
            }
        }
    }
    return result;
}
