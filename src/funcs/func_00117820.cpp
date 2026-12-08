struct Vector3 {
    float x;
    float y;
    float z;
};

struct Mark_00117560 {
    Vector3 position;
    float x;
    float y;
    int value;
};

struct Player_00117820 {
    char unknown_00[0x44];
    Vector3 position;
};

struct Game {
    void *func_000128C0(int id);
};

struct Object_00117510 {
    char unknown_000[0x48];
    Mark_00117560 marks[30];
    float distances[30];
    unsigned int order[30];
    unsigned int count;

    void func_001175E0(int unused, int first, int last);
    int func_00117820();
};

extern Game *data_0022FCE0;
float __fastcall func_0014C530(const Vector3 *from, const Vector3 *to);

// Object 0xea's class: notes each mark's distance from object 0x4c (func_0014C530) and its index, and sorts the
// marks by distance (func_001175E0) when there are two or more. 0 without object 0x4c.
int Object_00117510::func_00117820()
{
    Player_00117820 *player = (Player_00117820 *)data_0022FCE0->func_000128C0(0x4c);
    if (!player) {
        return 0;
    }
    unsigned int n = 0;
    for (unsigned int i = 0; i < count; i++) {
        float distance = func_0014C530(&marks[i].position, &player->position);
        distances[n] = distance;
        order[n] = i;
        n++;
    }
    if (n > 1) {
        func_001175E0(0, 0, n - 1);
    }
    return 1;
}
