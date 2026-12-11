struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// Object 0x50: a state machine started by func_000850C0.
struct Object_00086060 {
    void func_000850C0(int state, Vector3 *position, Vector3 *direction, Vector3 *start, int value);
};

// The states object 0x50 is started in, by kind (0: met, 1: missed).
extern int data_001EB928[];

// A player object (id + 0xc): the id of the object it rides at +0x8d4.
struct Player_00014CE0 {
    char unknown_000[0x8d4];
    int ride;
};

// The object a player rides: a value at +0x8 and its owner at +0xca0.
struct Ride_00014CE0 {
    char unknown_000[8];
    int value;
    char unknown_00c[0xc94];
    int owner;
};

// The object at data_001EB938.
struct Object_00014A80 {
    char unknown_00[8];
    int type;
    char unknown_0c[0x10];
    int first;
    int second;

    int func_00014CE0(int id, int index, void *position, Vector3 *up, void *target, int kind);
};

// With type 2 and `id` the player at +0x1c, starts object 0x50 at the given points: kind 0 checks whether player
// `index` rides something of the same owner as the first's ride (state 0 with that ride's +0x8, type 1) or not
// (state 1, -1); any other kind starts its own state with -1. Both of the latter set type 0 and +0x20 to -1.
// Returns 1 when object 0x50 was started, else 0.
int Object_00014A80::func_00014CE0(int id, int index, void *position, Vector3 *up, void *target, int kind)
{
    Ride_00014CE0 *ride;
    Object_00086060 *object;
    object = (Object_00086060 *)data_0022FCE0->func_000128C0(0x50);
    if (type == 2 && object && id == first) {
        Player_00014CE0 *player = (Player_00014CE0 *)data_0022FCE0->func_000128C0(id + 0xc);
        if (player) {
            ride = (Ride_00014CE0 *)data_0022FCE0->func_000128C0(player->ride);
            if (ride) {
                if (kind == 0) {
                    Player_00014CE0 *other = (Player_00014CE0 *)data_0022FCE0->func_000128C0(index + 0xc);
                    if (other) {
                        Ride_00014CE0 *otherRide = (Ride_00014CE0 *)data_0022FCE0->func_000128C0(other->ride);
                        if (otherRide && ride->owner == otherRide->owner) {
                            object->func_000850C0(data_001EB928[0], (Vector3 *)position, up, (Vector3 *)target, otherRide->value);
                            type = 1;
                            return 1;
                        }
                    }
                    object->func_000850C0(data_001EB928[1], (Vector3 *)position, up, (Vector3 *)target, -1);
                    type = 0;
                    second = -1;
                    return 1;
                } else {
                    object->func_000850C0(data_001EB928[kind], (Vector3 *)position, up, (Vector3 *)target, -1);
                }
                type = 0;
                second = -1;
                return 1;
            }
        }
    }
    return 0;
}
