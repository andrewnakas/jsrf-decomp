// One of the 15 pieces of the graffiti being edited (0x30 bytes).
struct Piece_001226B0 {
    int id;
    char unknown_04[2];
    unsigned short colour;
    char unknown_08[0x28];
};

struct Object_00070850 {
    void func_00070960(int index);
};

struct Object_00120420 {
    char unknown_0000[0xda4];
    int choice;
    Piece_001226B0 pieces[15];
    char unknown_1078[0xa2];
    unsigned short colours[2];

    int func_00127070();
    void func_001226B0();
};

// The colour group of a piece id: 0 below 0x24, 1 below 0x5e, 2 below 0x84, -1 otherwise.
inline int group(int id)
{
    if (id >= 0x84 || id < 0) {
        return -1;
    }
    if (id >= 0x5e) {
        return 2;
    }
    if (id >= 0x24) {
        return 1;
    }
    return 0;
}

// Steps the colour of the chosen piece (+0xda4) up or down with func_00127070 (sound 1 each), wrapping within its
// group's count (6 for group 0, 2 for group 1; other groups and empty pieces are left alone), and keeps it as the
// group's colour. With no piece chosen (-2: group 0, -1: group 1) a change recolours every piece of that group.
void Object_00120420::func_001226B0()
{
    if (pieces[choice].id < 0 && choice >= 0) {
        return;
    }
    int count;
    if (choice >= 0) {
        switch (group(pieces[choice].id)) {
        case 0:
            count = 6;
            break;
        case 1:
            count = 2;
            break;
        default:
            return;
        }
    } else {
        count = choice == -2 ? 6 : 2;
    }
    int colour;
    if (choice < 0) {
        if (choice == -2) {
            colour = colours[0];
        } else {
            colour = colours[1];
        }
    } else {
        colour = pieces[choice].colour;
    }
    int changed = 0;
    if (func_00127070() > 0) {
        changed = 1;
        colour++;
        ((Object_00070850 *)this)->func_00070960(1);
    }
    if (func_00127070() < 0) {
        changed = 1;
        colour--;
        ((Object_00070850 *)this)->func_00070960(1);
    }
    if (colour < 0) {
        colour = count - 1;
    }
    if (colour >= count) {
        colour = 0;
    }
    if (choice < 0) {
        if (!changed) {
            return;
        }
        for (int i = 0; i < 15; i++) {
            int kind = group(pieces[i].id);
            if ((kind == 0 && choice == -2) || (kind == 1 && choice == -1)) {
                pieces[i].colour = colour;
            }
        }
        if (choice == -2) {
            colours[0] = colour;
        } else {
            colours[1] = colour;
        }
    } else {
        pieces[choice].colour = colour;
        int kind = group(pieces[choice].id);
        if (kind == 0) {
            colours[0] = colour;
        } else if (kind == 1) {
            colours[1] = colour;
        }
    }
}
