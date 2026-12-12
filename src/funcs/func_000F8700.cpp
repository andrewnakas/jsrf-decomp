struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;
extern unsigned int data_0021C450[];

// An entry of the buffer at 0x50 (0x114 bytes): its text first.
struct Entry_000F8700 {
    char text[0x114];
};

// The child of Node whose table is at 0x1D07B0 (constructor func_000F96A0).
struct Object_000F96A0 {
    char unknown_000[0x50];
    Entry_000F8700 *entries;

    int func_000F81B0(const char *text);
    int func_000F8700(int index);
};

// Scans the text of entry `index` of the buffer at 0x50 by the kinds func_000F81B0 gives each place, until kind 0x10:
// kind 0xe opens a group (0xf closes it); inside, a character whose data_0021C450 value is setting 0xd marks it found,
// and the first place after the closed group then gives the result; at kind 0x10 the third character on does. The
// result is that character less `index`.
// Retail keeps the text pointer in edx through the loop across each call to func_000F81B0: it was compiled seeing
// that the callee leaves edx alone. With func_000F81B0's body in this file (it rides along below) the compiler knows
// that too; with a plain declaration it keeps the pointer in a callee-saved register.
int Object_000F96A0::func_000F8700(int index)
{
    int found = 0;
    int state = 0;
    int setting = data_0022FCE0->func_000127E0(0xd);
    const char *text = entries[index].text;
    int kind;
    while ((kind = func_000F81B0(text)) != 0x10) {
        switch (state) {
        case 0:
            if (kind == 0xe) {
                state = 1;
                text += 2;
            } else if (kind == 0xf) {
                state = 3;
                text += 2;
            }
            break;
        case 1:
            if (kind == 0xf) {
                state = 3;
                text += 2;
            } else if (data_0021C450[*text] == setting) {
                found = 1;
                state = 2;
            }
            break;
        case 2:
            if (kind == 0xf) {
                state = 3;
                text += 2;
            }
            break;
        case 3:
            if (found) {
                return *text - index;
            }
            state = 0;
            break;
        }
        text++;
    }
    return text[3] - index;
}

// Rides along: the body of src/funcs/func_000F81B0.cpp. A member of Object_000F96A0 (func_000F8360 and
// func_000F8700 pass this in ecx; it is not read). Classifies the text at `text`: 1 for a lead byte 0x80-0x9f, 0
// unless it starts with '$'; then by the next character: c 3, x 5, $ 6, r 7, e 8, v 9, j 10, s 11, n 12, p 13, b
// followed by c, j or o 14 to 16, a, f, m, h, o and g 17 to 22, anything else 2. (After "$b" and another character
// the result is left unset.)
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
