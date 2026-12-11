/* fuzzy: 40.3 */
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

// Not byte-matchable: retail keeps the text pointer in edx through the loop, relying on edx surviving each call to
// func_000F81B0 (which preserves it); this source keeps it in a callee-saved register.
//
// Scans the text of entry `index` of the buffer at 0x50 by the kinds func_000F81B0 gives each place, until kind 0x10:
// kind 0xe opens a group (0xf closes it); inside, a character whose data_0021C450 value is setting 0xd marks it found,
// and the first place after the closed group then gives the result; at kind 0x10 the third character on does. The
// result is that character less `index`.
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
