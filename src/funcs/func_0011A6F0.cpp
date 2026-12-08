struct Game {
    void *func_000128C0(int id);
};

struct Object_00074E50 {
    int func_00074E70(int list, int index);
};

// What func_0003A690 reports about an item (0x28 bytes).
struct Info_0011A6F0 {
    unsigned int value_00;
    unsigned int value_04;
    unsigned int value_08;
    unsigned int value_0c;
    unsigned int value_10;
    unsigned int value_14;
    unsigned int value_18;
    char unknown_1c[0xc];
};

struct Object_00039BE0 {
    int func_0003A690(unsigned int id, int kind, int slot, void *info);
};

struct Object_0011A210 {
    char unknown_00[0x44];
    int mode;
    int unknown_48;
    int value_4c;

    int func_0011A6F0();
};

extern Game *data_0022FCE0;
extern Object_00039BE0 data_001EFFB0;
extern int data_0021C098[];

// Whether the current course (func_00074E70 of object 0x128a) has a value of 5 or more in each of its checks:
// kind 0 and 1, then kind 2 or 3 by course (course 11 and above 13: none); courses 5 and 7 also need the other's.
// 0 without object 0x128a.
int Object_0011A210::func_0011A6F0()
{
    Object_00074E50 *settings = (Object_00074E50 *)data_0022FCE0->func_000128C0(0x128a);
    if (!settings) {
        return 0;
    }
    int course = settings->func_00074E70(mode + 8, value_4c);
    Info_0011A6F0 info;
    data_001EFFB0.func_0003A690(data_0021C098[course], 0, 0, &info);
    if (info.value_0c < 5) {
        return 0;
    }
    switch (course) {
    case 5:
        data_001EFFB0.func_0003A690(data_0021C098[7], 0, 0, &info);
        if (info.value_0c < 5) {
            return 0;
        }
        break;
    case 7:
        data_001EFFB0.func_0003A690(data_0021C098[5], 0, 0, &info);
        if (info.value_0c < 5) {
            return 0;
        }
        break;
    }
    data_001EFFB0.func_0003A690(data_0021C098[course], 1, 0, &info);
    if (info.value_08 < 5) {
        return 0;
    }
    switch (course) {
    case 5:
        data_001EFFB0.func_0003A690(data_0021C098[7], 1, 0, &info);
        if (info.value_08 < 5) {
            return 0;
        }
        break;
    case 7:
        data_001EFFB0.func_0003A690(data_0021C098[5], 1, 0, &info);
        if (info.value_08 < 5) {
            return 0;
        }
        break;
    }
    switch (course) {
    case 1:
    case 2:
    case 6:
    case 7:
    case 10:
    case 12:
        data_001EFFB0.func_0003A690(data_0021C098[course], 2, 0, &info);
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 13:
        data_001EFFB0.func_0003A690(data_0021C098[course], 3, 0, &info);
        break;
    }
    if (info.value_0c < 5) {
        return 0;
    }
    switch (course) {
    case 5:
        data_001EFFB0.func_0003A690(data_0021C098[7], 2, 0, &info);
        if (info.value_0c < 5) {
            return 0;
        }
        break;
    case 7:
        data_001EFFB0.func_0003A690(data_0021C098[5], 3, 0, &info);
        if (info.value_0c < 5) {
            return 0;
        }
        break;
    }
    return 1;
}
