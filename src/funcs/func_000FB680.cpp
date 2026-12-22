extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
extern "C" unsigned int __cdecl strlen(const char *text);
extern "C" char *strcpy(char *destination, const char *source);

struct Object_00043700 {
    int func_00043700();
};

// An entry of the 0x14-byte line table the global points at: its kind and its text.
struct Line_000FA780 {
    int kind;
    char unknown_04[8];
    unsigned int count;
    const char *text;
};

// The child of Object_000FDDC0 whose table is at 0x1D1B20 (the text box of a line).
struct Object_000FB530 {
    char unknown_00[0x7c];
    int line;
    char unknown_80[0x34];
    char *text;
    char unknown_b8[0xc];
    int value;

    void func_000FB680(int name);
};

extern Line_000FA780 *data_0025889C;
extern Object_00043700 data_001FC724;
extern const char **data_0021BC60[];
extern unsigned int data_0021C450[];

int func_000FB2E0(unsigned int index);

// Builds the text of the line: copies its text, keeping the two-byte characters (lead byte 0x80-0x9f) and the
// escapes $E $N $R $a $e $n $r, and puts the name `name` (in the current language) in place of $P / $p. A line of
// kind 3 gets the text of line func_000FB2E0(value) appended. A text shorter than 256 bytes is kept at 0xb4 unless
// one is there already.
void Object_000FB530::func_000FB680(int name)
{
    if (!data_0025889C[line].text) {
        return;
    }
    char ch;
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    char *out = buffer;
    const char *p = data_0025889C[line].text;
    while ((ch = *p) != 0) {
        unsigned short c = ch & 0xff;
        if (c >= 0x80 && c < 0xa0) {
            *(unsigned short *)out = *(const unsigned short *)p;
            out += 2;
            p += 2;
        } else if (c == '$') {
            switch (p[1]) {
            case 'P':
            case 'p': {
                int length = strlen(data_0021BC60[data_001FC724.func_00043700()][data_0021C450[name]]);
                memcpy(out, data_0021BC60[data_001FC724.func_00043700()][data_0021C450[name]], length);
                out += length;
                // FAKEMATCH: both steps are the same. The extra use of `length` gives it ebx (0x000FB755) and `out` ebp
                // (0x000FB6BA) as in retail; without it the two registers are swapped.
                if (length) {
                    p += 2;
                } else {
                    p += 2;
                }
                break;
            }
            case 'E':
            case 'N':
            case 'R':
            case 'a':
            case 'e':
            case 'n':
            case 'r':
                *(unsigned short *)out = *(const unsigned short *)p;
                out += 2;
                p += 2;
                break;
            }
        } else {
            *out = ch;
            out++;
            p++;
        }
    }
    if (data_0025889C[line].kind == 3) {
        strcpy(out, data_0025889C[func_000FB2E0(value)].text);
    }
    unsigned int total = strlen(buffer);
    if (total < 0x100 && !this->text) {
        this->text = new char[total + 1];
        strcpy(this->text, buffer);
    }
}
