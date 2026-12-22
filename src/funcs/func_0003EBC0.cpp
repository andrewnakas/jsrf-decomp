struct Vector3 {
    float x;
    float y;
    float z;
};

float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

// The focus object: its position at +0x44.
struct Focus_0003EBC0 {
    char unknown_00[0x44];
    Vector3 position;
};

struct Game {
    char unknown_0000[0x87ec];
    Focus_0003EBC0 *focus;
    int frame;
    int unknown_87f4;
};

extern Game *data_0022FCE0;

// A model in the table at 0x2314B8 (by the low byte of its key): its 3-bit slots in the word at +0xa4.
struct Model_0003EBC0 {
    char unknown_000[0x98];
    unsigned int slots;
    int key;
    char unknown_0a0[4];
    unsigned int bits;
    char unknown_0a8[0x5c];
    Model_0003EBC0 *next;
};

extern Model_0003EBC0 *data_002314B8[0x100];

// What the object holds about one frame (0x3c bytes): the frame, a value of the game, a distance and a weight per
// slot of the model.
struct Sighting_0003EBC0 {
    int active;
    int frame;
    int unknown_08;
    int unknown_0c;
    float distance;
    float weights[10];
};

// The thing whose sightings are kept: its key at +0x58, its body at +0x54 (position at +0x90).
struct Body_0003EBC0 {
    char unknown_00[0x90];
    Vector3 position;
};

// The node class whose table is at 0x1CA558.
struct Object_0003F760 {
    char unknown_00[0x54];
    Body_0003EBC0 *body;
    int key;
    char unknown_5c[0x38];
    Sighting_0003EBC0 sightings[4];
    unsigned int count;

    void func_0003EBC0();
};

inline Model_0003EBC0 *findModel(int key)
{
    int hash = key;
    hash &= 0xff;
    Model_0003EBC0 *model = data_002314B8[hash];
    while (model) {
        if (model->key == key)
            return model;
        model = model->next;
    }
    return 0;
}

// Records the game's current frame: an existing sighting for it gets the distance from the focus to the body; else,
// while there is room for four, a new one with distance 1000 and a weight of 1 for every slot of the model at 7.
void Object_0003F760::func_0003EBC0()
{
    Sighting_0003EBC0 *sighting = 0;
    for (unsigned int i = 0; i < count; i++) {
        if (sightings[i].frame == data_0022FCE0->frame) {
            sighting = &sightings[i];
            break;
        }
    }
    if (sighting) {
        sighting->distance = func_0014C530(&data_0022FCE0->focus->position, &body->position);
    } else if (count < 4) {
        sightings[count].active = 1;
        sightings[count].frame = data_0022FCE0->frame;
        sightings[count].unknown_08 = data_0022FCE0->unknown_87f4;
        sightings[count].unknown_0c = 0;
        sightings[count].distance = 1000.0f;
        Model_0003EBC0 *model = findModel(key);
        for (unsigned int j = 0; j < model->slots; j++) {
            if ((model->bits >> (j * 3) & 7) != 7)
                sightings[count].weights[j] = 0.0f;
            else
                sightings[count].weights[j] = 1.0f;
        }
        count++;
    }
}
