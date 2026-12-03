struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00070850 {
    void func_00070960(int index);
};

// A colour of the canvas palette (three words).
struct Entry_00227768 {
    int value_0;
    int value_4;
    int value_8;
};

// The class of object 0x1de2.
struct Object_00120420 {
    char unknown_0000[0x1c8];
    int state;
    int screen;
    int unknown_1d0;
    int unknown_1d4;
    char unknown_01d8[0x34];
    int unknown_20c;
    char unknown_0210[0x268];
    Entry_00227768 swatch;
    char unknown_0484[0x6f0];
    int mode;
    char unknown_0b78[0x30];
    unsigned int held[4];
    char unknown_0bb8[0x10];
    float unknown_bc8;
    char unknown_0bcc[0x1d8];
    int choice;
    char unknown_0da8[0x344];
    int unknown_10ec;
    int unknown_10f0;
    int unknown_10f4;
    char unknown_10f8[0x10];
    int unknown_1108;
    char unknown_110c[0x24];
    int unknown_1130;
    int unknown_1134;
    int unknown_1138;
    int unknown_113c;
};

// The class whose table is at 0x1DA350 (destructor 0x127E60).
struct Object_00127E60 {
    char unknown_00[0x44];
    int state;
    int layout;
    char unknown_4c[4];
    int cursor;
    char unknown_54[4];
    int saved;
    char unknown_5c[0x2c];
    int unknown_88;
    char unknown_8c[0xa0];
    int unknown_12c;

    void func_00127FD0();
};

// Buttons held and newly pressed this frame.
extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;

// The entries of the two menu pages (eight each) and the palette per mode and layout.
extern int data_00227720[];
extern Entry_00227768 data_00227768[];

// The tool menu of object 0x1de2: 0x4000 / 0x8000 (pressed, or held more than 25 frames, which drops the count back to
// 20) move the cursor at +0x50 over the entries of the page (6 on page 2, 7 or none on page 3) with sound 3, wrapping.
// 2 or 8 goes back from page 3 to page 2, or closes the menu (state 3, screen 7). 1 or 4 picks the entry from
// data_00227720 with sound 0: 5 opens page 3, 0x10 returns to page 2, anything else becomes the screen and does its
// own setup.
void Object_00127E60::func_00127FD0()
{
    unsigned short last = 0;
    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    if (menu->state == 2) {
        last = 6;
    } else if (menu->state == 3) {
        last = 7;
        if (unknown_12c == 0) {
            last = 0;
        }
    }
    if (data_00251EE4 & 0x4000) {
        menu->held[2]++;
    } else {
        menu->held[2] = 0;
    }
    if (data_00251EE4 & 0x8000) {
        menu->held[3]++;
    } else {
        menu->held[3] = 0;
    }
    if ((data_00251EE8 & 0x4000) || menu->held[2] > 25) {
        ((Object_00070850 *)menu)->func_00070960(3);
        if (menu->held[2] > 25) {
            menu->held[2] = 20;
        }
        if (--cursor < 0) {
            cursor = last;
        }
    }
    if ((data_00251EE8 & 0x8000) || menu->held[3] > 25) {
        ((Object_00070850 *)menu)->func_00070960(3);
        if (menu->held[3] > 25) {
            menu->held[3] = 20;
        }
        if (++cursor > last) {
            cursor = 0;
        }
    }
    if (cursor > last) {
        cursor = 0;
    }
    if (!(data_00251EE8 & 0xa)) {
        if (data_00251EE8 & 5) {
            ((Object_00070850 *)menu)->func_00070960(0);
            unsigned short page = 0;
            if (menu->state == 3) {
                page = 8;
            }
            int entry = data_00227720[cursor + page];
            if (entry == 5) {
                menu->state = 3;
                saved = cursor;
                cursor = 0;
                return;
            }
            if (entry == 0x10) {
                menu->state = 2;
                cursor = saved;
                return;
            }
            state = 3;
            menu->screen = entry;
            menu->unknown_1d0 = 0;
            menu->unknown_bc8 = -482.0f;
            menu->unknown_1d4 = 0;
            switch (entry) {
            case 3:
                menu->swatch.value_0 = data_00227768[menu->mode * 5 + layout].value_0;
                menu->swatch.value_4 = data_00227768[menu->mode * 5 + layout].value_4;
                menu->swatch.value_8 = data_00227768[menu->mode * 5 + layout].value_8;
                break;
            case 6:
                menu->unknown_113c = 0;
                menu->unknown_1138 = 1;
                break;
            case 7:
                menu->unknown_1130 = 1;
                break;
            case 4:
                menu->unknown_1134 = 1;
                break;
            case 8:
                menu->unknown_10ec = 0;
                menu->unknown_10f0 = 0;
                menu->unknown_10f4 = 0;
                menu->unknown_1108 = 0;
                menu->unknown_20c = 0;
                unknown_88 = 0;
                break;
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                menu->choice = 0;
                break;
            }
        }
        return;
    }
    if (menu->state == 3) {
        menu->state = 2;
        cursor = saved;
        ((Object_00070850 *)menu)->func_00070960(2);
    } else {
        state = 3;
        menu->screen = 7;
        menu->unknown_1d0 = 0;
        menu->unknown_bc8 = -482.0f;
        menu->unknown_1d4 = 0;
        menu->unknown_1130 = 1;
        ((Object_00070850 *)menu)->func_00070960(2);
    }
}
