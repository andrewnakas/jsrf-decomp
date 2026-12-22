extern "C" {
unsigned int strlen(const char *string);
char *strcpy(char *destination, const char *source);
void *memcpy(void *destination, const void *source, unsigned int size);
void *memset(void *destination, int value, unsigned int size);
}

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern const char **data_0021BC60[];
extern unsigned int data_0021C450[];

struct Line_000FA780 {
    int kind;
    char unknown_04[8];
    unsigned int count;
    const char *text;
};

extern Line_000FA780 *data_00258898;

int func_000FB2E0(unsigned int index);

static __forceinline float measureString(const char *s)
{
    float w = 0.0f;
    char ch;
    while ((ch = *s) != 0) {
        if ((unsigned int)(ch & 0xff) < 0x80) {
            w += 21.0f;
            s++;
        } else {
            w += 26.0f;
            s += 2;
        }
    }
    return w;
}

// The child of Object_000FDDC0 whose table is at 0x1D08E0.
struct Object_000FAB60 {
    char unknown_00[0x7c];
    int index;
    char unknown_80[0x38];
    char *formatted;
    char unknown_bc[0x2c];
    unsigned int suffixKey;

    float func_000FA8A0(int player);
};

// Formats the dialogue line at data_00258898[index].text into a 256-byte buffer, stripping $E/$N/$R/$a/$e/$n/$r tags,
// substituting $P/$p with the localised player name from data_0021BC60, appending the kind-3 suffix less 6 chars,
// copying to formatted at 0xb8 if not yet allocated, and returning the computed pixel width (21/26 per char).
float Object_000FAB60::func_000FA8A0(int player)
{
    if (!data_00258898[index].text)
    {
        return 0.0f;
    }
    char ch;
    char buffer[256];
    float width = 0.0f;
    memset(buffer, 0, sizeof(buffer));
    const char *p = data_00258898[index].text;
    char *out = buffer;
    while ((ch = *p) != 0)
    {
        unsigned short c = ch & 0xff;
        if (c >= 0x80 && c < 0xa0)
        {
            *(unsigned short *)out = *(const unsigned short *)p;
            width += 26.0f;
            out += 2;
            p += 2;
        }
        else if (c == '$')
        {
            switch (p[1])
            {
            case 'P':
            case 'p': {
                int len = strlen(data_0021BC60[data_001FC724.func_00043700()][data_0021C450[player]]);
                float subWidth = measureString(data_0021BC60[data_001FC724.func_00043700()][data_0021C450[player]]);
                // FAKEMATCH: both copies are the same (`p` is never 3). With the two extra uses of `p` the compiler
                // loads the text into edx (0x000FA8B5) and copies it to ebp only at the loop (0x000FA8E0), as retail.
                if (p == (const char *)3)
                {
                    memcpy(out, data_0021BC60[data_001FC724.func_00043700()][data_0021C450[player]], len);
                }
                else
                {
                    memcpy(out, data_0021BC60[data_001FC724.func_00043700()][data_0021C450[player]], len);
                }
                width += subWidth;
                out += len;
                p += 2;
                break;
            }
            case 'E':
            case 'N':
            case 'R':
            case 'a':
            case 'e':
            case 'n':
            case 'r':
                p += 2;
                break;
            }
        }
        else
        {
            *out = ch;
            width += 21.0f;
            out++;
            p++;
        }
    }
    if (data_00258898[index].kind == 3)
    {
        strcpy(out, data_00258898[func_000FB2E0(suffixKey)].text);
        out[strlen(data_00258898[func_000FB2E0(suffixKey)].text) - 6] = '\0';
    }
    unsigned int total = strlen(buffer);
    if (total < 0x100 && !formatted)
    {
        formatted = new char[total + 1];
        strcpy(formatted, buffer);
    }
    return width;
}
