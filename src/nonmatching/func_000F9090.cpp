/* fuzzy: 46.2 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

extern "C" void *memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);
float func_0003D750(float scale, int text);
unsigned int func_0014C690(float value);
int func_00145CCB(char *buffer, const char *format, ...);
int func_000FE690(const char *text);

// One line of the text (0x114 bytes): its kind at 0x100, the lines to step at 0x104 (and 0x108 for kind 1), its x
// at 0x10c and its y at 0x110.
struct Line_000F8930 {
    char text[0x100];
    int kind;
    int step;
    int step_108;
    int x;
    float y;
};

// A direct child of Node (table 0x1D07B0) that shows its lines of text a character or a code at a time.
struct Object_000F96A0 : Node {
    char unknown_040[8];
    unsigned int last;
    char *text;
    Line_000F8930 *lines;
    char unknown_054[0x100];
    unsigned int filled;
    unsigned int count;
    char unknown_15c[8];
    unsigned int marked;
    char unknown_168[0x28];
    int x;

    int func_000F81B0(const char *text);
    int func_000F87D0(int column, char *out);
    int func_000F8890(const char *text, char *out);
    void func_000F9090();
};

// Lays the text out: counts its "$r"-ended lines, allocates and clears that many 0x114-byte lines, then copies the
// text into them, a character or a code (func_000F81B0) at a time, until the lines or the text run out. Line codes
// set the kind (and the lines to step) of the current line; "$v" and "$b?" write a number or a value in place.
// With bit 30 of last each line gets y = 240 - 13 * line number and the object's x; with bit 31 every line starts
// with "$x000" whose digits become the colour func_0014C690(320 - 0.5 * width) of the text since the last "$x" (or
// "$n" pair).
//
// Not matching yet: the frame is 0x110 against retail's 0x114 and the registers are allocated differently from the
// start (retail counts the lines in eax over a second pointer in edi). Retail keeps 0x80000000 in edx across the
// func_000F81B0 call and tests last with it in the default case and in the "$n" case; with func_000F81B0's body
// riding along below the compiler keeps it too. At the end of a line (code 7) with bit 31 set, retail also reloads
// the remaining length from the stack slot that the width func_0014C690 gave was just stored to, so the remaining
// length becomes that width; this source does the same.
void Object_000F96A0::func_000F9090()
{
    const char *text = this->text;
    unsigned int step = 0;
    unsigned int remaining = func_000FE690(text);
    const char *scan = this->text;
    unsigned int lines = 0;
    do {
        while (*scan++ != '$' || *scan++ != 'r') {
        }
        lines++;
    } while (*scan++ != 0);
    count = lines;
    this->lines = (Line_000F8930 *)operator new(lines * sizeof(Line_000F8930));
    memset(this->lines, 0, count * sizeof(Line_000F8930));
    int column = 0;
    unsigned int number = 0;
    int digits;
    char colour[0x100];
    int used = 0;
    while (remaining != 0) {
        if ((last & 0x80000000) && column == 0) {
            this->lines[filled].text[0] = '$';
            this->lines[filled].text[1] = 'x';
            this->lines[filled].text[2] = '0';
            this->lines[filled].text[3] = '0';
            this->lines[filled].text[4] = '0';
            column = 5;
            digits = 2;
        }
        switch (func_000F81B0(text)) {
        case 7: {
            this->lines[filled].text[column] = 0;
            Line_000F8930 *line = &this->lines[filled];
            text += 2;
            remaining -= 2;
            column = 0;
            if (line->kind != 1) {
                if (step == 0) {
                    line->step = 1;
                } else {
                    line->step = step - filled;
                }
            }
            if (last & 0x40000000) {
                number++;
                this->lines[filled].y = 240.0f - (float)number * 13.0f;
                this->lines[filled].x = x;
            }
            if (last & 0x80000000) {
                colour[used] = 0;
                remaining = func_0014C690(func_0003D750(1.0f, (int)colour));
                func_00145CCB(colour, "%03d", func_0014C690(320.0f - (float)remaining * 0.5f));
                this->lines[filled].text[digits] = colour[0];
                this->lines[filled].text[digits + 1] = colour[1];
                this->lines[filled].text[digits + 2] = colour[2];
                used = 0;
            }
            filled++;
            step = 0;
            break;
        }
        case 9:
            column += func_000F87D0(text[2], &this->lines[filled].text[column]);
            text += 3;
            remaining -= 3;
            break;
        case 10:
            step = text[2];
            text += 3;
            remaining -= 3;
            break;
        case 11:
            this->lines[filled].kind = 1;
            this->lines[filled].step = text[2] - filled;
            this->lines[filled].step_108 = text[3] - filled;
            text += 4;
            remaining -= 4;
            break;
        case 8:
            this->lines[filled].kind = 4;
            marked = filled;
            text += 2;
            remaining -= 2;
            break;
        case 12:
            number++;
            this->lines[filled].text[column++] = *text++;
            this->lines[filled].text[column++] = *text++;
            remaining -= 2;
            if (last & 0x80000000) {
                colour[used] = 0;
                unsigned int width = func_0014C690(func_0003D750(1.0f, (int)colour));
                func_00145CCB(colour, "%03d", func_0014C690(320.0f - (float)width * 0.5f));
                this->lines[filled].text[digits] = colour[0];
                this->lines[filled].text[digits + 1] = colour[1];
                this->lines[filled].text[digits + 2] = colour[2];
                this->lines[filled].text[column] = '$';
                this->lines[filled].text[column + 1] = 'x';
                this->lines[filled].text[column + 2] = '0';
                this->lines[filled].text[column + 3] = '0';
                this->lines[filled].text[column + 4] = '0';
                digits = column + 2;
                column += 5;
                used = 0;
            }
            break;
        case 13:
            this->lines[filled].kind = 2;
            text += 2;
            remaining -= 2;
            break;
        case 22:
            column += func_000F8890(text, &this->lines[filled].text[column]);
            text += 4;
            remaining -= 4;
            break;
        case 17:
            this->lines[filled].kind = 3;
            text += 2;
            remaining -= 2;
            break;
        default:
            if (last & 0x80000000) {
                colour[used++] = *text;
            }
            this->lines[filled].text[column++] = *text++;
            remaining--;
            break;
        }
        if (filled >= count) {
            break;
        }
    }
}

// Rides along: the body of src/funcs/func_000F81B0.cpp.
int Object_000F96A0::func_000F81B0(const char *text)
{
    unsigned short c = text[0] & 0xff;
    if (c >= 0x80 && c < 0xa0) {
        return 1;
    }
    int kind;
    if (c == '$') {
        switch (text[1]) {
        case 'c':
            kind = 0x3;
            break;
        case 'n':
            kind = 0xc;
            break;
        case 'r':
            kind = 0x7;
            break;
        case 'e':
            kind = 0x8;
            break;
        case '$':
            kind = 0x6;
            break;
        case 's':
            kind = 0xb;
            break;
        case 'v':
            kind = 0x9;
            break;
        case 'j':
            kind = 0xa;
            break;
        case 'x':
            kind = 0x5;
            break;
        case 'p':
            kind = 0xd;
            break;
        case 'b':
            switch (text[2]) {
            case 'c':
                kind = 0xe;
                break;
            case 'j':
                kind = 0xf;
                break;
            case 'o':
                kind = 0x10;
                break;
            }
            break;
        case 'a':
            kind = 0x11;
            break;
        case 'f':
            kind = 0x12;
            break;
        case 'm':
            kind = 0x13;
            break;
        case 'h':
            kind = 0x14;
            break;
        case 'o':
            kind = 0x15;
            break;
        case 'g':
            kind = 0x16;
            break;
        default:
            kind = 2;
            break;
        }
    } else {
        kind = 0;
    }
    return kind;
}
