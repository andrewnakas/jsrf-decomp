struct Object_00070850 {
    void func_00070960(int index);
};

// A key of the on-screen keyboard: its slot and its code on each of the three pages.
struct Kind_00226AB0 {
    int slot;
    int codes[3];
};

// One character of the name being typed (0x30 bytes).
struct Letter_00123C80 {
    int code;
    unsigned char mark;
    char unknown_05;
    unsigned short style;
    char unknown_08[0x28];
};

extern int data_00226750[];
extern Kind_00226AB0 data_00226AB0[];
extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;

struct Object_00120420 {
    char unknown_0000[0xda8];
    Letter_00123C80 letters[15];
    char unknown_1078[0x74];
    int first;
    int second;
    int third;
    unsigned int repeats[4];
    int cursor;
    char unknown_110c[0x8];
    int value_1114;
    unsigned char flag_1118;
    char unknown_1119;
    unsigned short style_111a;
    unsigned short style_111c;

    __forceinline int code()
    {
        return data_00226AB0[data_00226750[(first * 4 + third) * 18 + second]].codes[first];
    }

    int func_00127060();
    int func_00127070();
    void func_00123740(int index, int code);
    void func_00123BE0(int value);
    int func_00123C80();
};

// The name entry keyboard of object 0x1de2: the left and right shoulders (func_00127060) move the cursor
// through the 15 letters; with a key held (+0x1118) that has a style (+0x1114 not -1) the other stick
// (func_00127070) cycles the style of page 0 (6) or page 1 (2). The pad's directions, repeating after 25 frames,
// move over the keys of the current page (data_00226750 / data_00226AB0), skipping keys 0x384..0x386; B or Y
// jumps to the last key. A or X presses the key: -1 and 0x320 do nothing, 0x321..0x323 pick the page, 0x324
// returns 1, 0x325 clears the letter, 0x328/0x329 move the cursor, 0x32a clears the letter and moves on, 0x334
// calls func_00123BE0, 0x335 marks a voiced letter (codes 0x3d..0x41) here or before; any other key types its
// letter (func_00123740) with the page's style and moves on.
int Object_00120420::func_00123C80()
{
    if (func_00127060() > 0) {
        cursor++;
        if (cursor > 14) {
            cursor = 0;
        }
        return 0;
    }
    if (func_00127060() < 0) {
        if (--cursor < 0) {
            cursor = 14;
        }
        return 0;
    }
    if (flag_1118 && value_1114 != -1) {
        int style;
        int count;
        if (first == 0) {
            style = style_111a;
            count = 6;
        }
        if (first == 1) {
            style = style_111c;
            count = 2;
        }
        if (first != 2) {
            if (func_00127070() > 0) {
                style++;
            }
            if (func_00127070() < 0) {
                style--;
            }
            if (style < 0) {
                style = count - 1;
            }
            if (style >= count) {
                style = 0;
            }
            if (first == 0) {
                style_111a = style;
            } else {
                style_111c = style;
            }
        }
    }
    if (data_00251EE4 & 0x1000) {
        repeats[0]++;
    } else {
        repeats[0] = 0;
    }
    if (data_00251EE4 & 0x2000) {
        repeats[1]++;
    } else {
        repeats[1] = 0;
    }
    if (data_00251EE4 & 0x4000) {
        repeats[2]++;
    } else {
        repeats[2] = 0;
    }
    if (data_00251EE4 & 0x8000) {
        repeats[3]++;
    } else {
        repeats[3] = 0;
    }
    if ((data_00251EE8 & 0x8000) || repeats[3] > 25) {
        ((Object_00070850 *)this)->func_00070960(3);
        second++;
        if (repeats[3] > 25) {
            repeats[3] = 20;
        }
        if (second > 17) {
            second = 0;
        }
        if (code() == 0x385) {
            second++;
        }
        while (code() == 0x386) {
            second++;
        }
    } else if ((data_00251EE8 & 0x4000) || repeats[2] > 25) {
        ((Object_00070850 *)this)->func_00070960(3);
        second--;
        if (repeats[2] > 25) {
            repeats[2] = 20;
        }
        if (second < 0) {
            second = 17;
        }
        if (code() == 0x384) {
            second--;
        }
        while (code() == 0x386) {
            second--;
        }
    } else if ((data_00251EE8 & 0x2000) || repeats[1] > 25) {
        ((Object_00070850 *)this)->func_00070960(3);
        third++;
        if (repeats[1] > 25) {
            repeats[1] = 20;
        }
        if (third > 3) {
            third = 0;
        }
        if (code() == 0x385) {
            third = 0;
        }
        while (code() == 0x386) {
            if (++third > 3) {
                third = 0;
            }
        }
    } else if ((data_00251EE8 & 0x1000) || repeats[0] > 25) {
        ((Object_00070850 *)this)->func_00070960(3);
        third--;
        if (repeats[0] > 25) {
            repeats[0] = 20;
        }
        if (third < 0) {
            third = 3;
        }
        if (code() == 0x385) {
            third--;
        }
        while (code() == 0x386) {
            if (--third < 0) {
                third = 3;
            }
        }
    }
    if (code() == 0x384) {
        second++;
    }
    if (code() == 0x385) {
        if (--second < 0) {
            second = 17;
        }
    }
    if (!(data_00251EE8 & 0xa)) {
        int key = code();
        if (key >= 0x320) {
            key = -1;
        }
        value_1114 = key;
        if (data_00251EE8 & 5) {
            ((Object_00070850 *)this)->func_00070960(1);
            key = code();
            switch (key) {
            case -1:
            case 0x320:
                break;
            case 0x321:
                first = 0;
                return 0;
            case 0x322:
                first = 1;
                return 0;
            case 0x323:
                first = 2;
                return 0;
            case 0x324:
                return 1;
            case 0x325:
                letters[cursor].code = -1;
                return 0;
            case 0x328:
                cursor++;
                if (cursor > 14) {
                    cursor = 0;
                }
                return 0;
            case 0x329:
                if (--cursor < 0) {
                    cursor = 14;
                }
                return 0;
            case 0x32a:
                letters[cursor].code = -1;
                if (cursor < 14) {
                    cursor++;
                }
                return 0;
            case 0x334:
                func_00123BE0(1);
                return 0;
            case 0x335:
                if (letters[cursor].code >= 0 && letters[cursor].code >= 0x3d && letters[cursor].code <= 0x41) {
                    letters[cursor].mark = 2;
                    return 0;
                }
                if (cursor != 0 && letters[cursor - 1].code >= 0x3d && letters[cursor - 1].code <= 0x41) {
                    letters[cursor - 1].mark = 2;
                }
                return 0;
            default:
                func_00123740(cursor, key);
                if (first == 0) {
                    letters[cursor].style = style_111a;
                }
                if (first == 1) {
                    letters[cursor].style = style_111c;
                }
                if (cursor < 14) {
                    cursor++;
                }
                return 0;
            }
        }
    } else {
        ((Object_00070850 *)this)->func_00070960(2);
        second = 17;
        third = 3;
    }
    return 0;
}
