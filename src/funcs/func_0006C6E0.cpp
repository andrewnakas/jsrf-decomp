struct Vector3 {
    float x;
    float y;
    float z;
};

struct Cell_000A6DC0 {
    char unknown_00[0x90];
};

int func_0004A6F0(Vector3 *point, Cell_000A6DC0 *cell);

struct Zone_0006C6E0 {
    char unknown_000[0x8];
    int unknown_008;
    int unknown_00c;
    char unknown_010[0x40];
    Cell_000A6DC0 cell_50;
    Cell_000A6DC0 cell_e0;
    char unknown_170[0x8];
    int unknown_178;
    int unknown_17c;
    int unknown_180;
    char unknown_184[0x8];
    Zone_0006C6E0 *next;
};

struct Item_0006C6E0 {
    Vector3 point;
    int unknown_0c;
    int unknown_10;
    int unknown_14;
    int unknown_18;
    int unknown_1c;
    int unknown_20;
    int unknown_24;
    int unknown_28;
    int unknown_2c;
    int unknown_30;
    Item_0006C6E0 *next;
};

struct Object_0006C6D0 {
    char unknown_00[0x4];
    Zone_0006C6E0 *zones;
    char unknown_08[0x4];
    Item_0006C6E0 *items;

    void func_0006C6E0();
};

void Object_0006C6D0::func_0006C6E0()
{
    for (Zone_0006C6E0 *zone = zones; zone; zone = zone->next) {
        zone->unknown_180 = 0;
        int hit = 0;
        for (Item_0006C6E0 *item = items; item; item = item->next) {
            if (item->unknown_30) {
                if (item->unknown_24 != zone->unknown_178) {
                    continue;
                }
                if (zone->unknown_008) {
                    if (func_0004A6F0(&item->point, &zone->cell_50)) {
                        hit = 1;
                    }
                } else {
                    if (func_0004A6F0(&item->point, &zone->cell_e0)) {
                        hit = 1;
                    } else if (func_0004A6F0(&item->point, &zone->cell_50)) {
                        if (!item->unknown_28) {
                            hit = 1;
                        }
                    }
                }
                if (hit) {
                    item->unknown_10 = zone->unknown_178;
                    item->unknown_14 = zone->unknown_17c;
                    break;
                }
            } else {
                if (item->unknown_2c) {
                    if (zone->unknown_008) {
                        if (func_0004A6F0(&item->point, &zone->cell_50)) {
                            hit = 1;
                        }
                    } else {
                        if (func_0004A6F0(&item->point, &zone->cell_e0)) {
                            hit = 1;
                        } else if (func_0004A6F0(&item->point, &zone->cell_50)) {
                            if (item->unknown_28) {
                                hit = 1;
                            }
                            item->unknown_18 = 1;
                        }
                    }
                }
                if (hit) {
                    item->unknown_1c = 1;
                    item->unknown_10 = zone->unknown_178;
                    item->unknown_14 = zone->unknown_17c;
                    if (zone->unknown_00c == -1) {
                        item->unknown_20 = 1;
                    } else {
                        zone->unknown_180 = item->unknown_0c + 1;
                    }
                    break;
                }
            }
        }
    }
}
