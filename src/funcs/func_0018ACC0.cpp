extern "C" int atexit(void (*function)());

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000851A0 {
    void func_000851A0(const Vector3 *position);
};

struct Object_00014A80 {
    virtual ~Object_00014A80();

    char unknown_04[8];
    Vector3 position;
};

extern Object_00014A80 data_001EB938;

void func_0018C900();

// Passes data_001EB938's position on to object 0x50, when the game exists, and registers its destructor.
void func_0018ACC0()
{
    if (data_0022FCE0) {
        Object_000851A0 *object = (Object_000851A0 *)data_0022FCE0->func_000128C0(0x50);
        if (object) {
            object->func_000851A0(&data_001EB938.position);
        }
    }
    atexit(func_0018C900);
}
