// The owner of the twenty ids at +0x44.
struct Object_000BAC20 {
    char unknown_00[0x44];
    int ids[20];

    void func_000BAD50(int id);
};

// Clears the first of the twenty ids at +0x44 that equals `id`.
void Object_000BAC20::func_000BAD50(int id)
{
    for (int i = 0; i < 20; i++) {
        if (ids[i] == id) {
            ids[i] = 0;
            return;
        }
    }
}
