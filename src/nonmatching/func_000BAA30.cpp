/* fuzzy: 88.5 */
struct Device_00251D6C;

extern Device_00251D6C *data_00251D6C;

// A stage model (Object_00047470): slots 3 and 4 set it up from the device, the stage's buffer and its data; the draw
// mode at +0x10, flags at +0x24, its texture at +0x44 and a scroll at +0x48..+0x54.
struct Model_000BAA30 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(Device_00251D6C *device, void *buffer, void *data);
    virtual void slot4(Device_00251D6C *device, void *buffer, void *data);

    char unknown_04[0xc];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x1c];
    int texture;
    float scale[2];
    float scroll[2];
};

// The objects of a stage (see func_00037550): the kind, the textures and the models.
struct StageObjects_00037550 {
    int kind;
    int stage;
    int *textures;
    char unknown_0c[0x14];
    Model_000BAA30 **models;
    char unknown_24[0x30];
    void *buffer;
};

unsigned int func_000BA510(int id);
unsigned int func_000BA620(int id);
unsigned int func_000BA700(int id);
int func_0004EAA0(int value);

// Sets up model `index` of the stage objects from its data: the flag word comes from func_000BA510 / BA620 / BA700 by
// the kind (or a default by index). Bit 31 picks the second set of draw modes (and flags bit 1), bit 25 slot 4 over
// slot 3, bit 29 the scrolled mode (with a quarter scale unless bit 26), bit 28 the other mode; then the texture: a
// new one (func_0004EAA0(1)) for bits 8-11, the stage's textures 4-7 for bits 7-4, or func_0004EAA0(0) for bit 26
// without bit 15.
void func_000BAA30(StageObjects_00037550 *objects, unsigned int index, void *data)
{
    unsigned int flags;
    switch (objects->kind) {
    case 1:
        flags = func_000BA510(index);
        break;
    case 2:
        flags = func_000BA620(index);
        break;
    case 3:
        flags = func_000BA700(index);
        break;
    case 4:
        flags = 0x20000800;
        break;
    default:
        switch (index) {
        case 0:
        case 1:
        case 2:
            flags = 0xa0000800;
            break;
        case 3:
            flags = 0xa2000800;
            break;
        default:
            flags = 0x20000800;
            break;
        }
        break;
    }
    Model_000BAA30 *model = objects->models[index];
    if (flags & 0x80000000) {
        model->flags |= 2;
        if (!(flags & 0x2000000)) {
            model->slot3(data_00251D6C, objects->buffer, data);
        } else {
            model->slot4(data_00251D6C, objects->buffer, data);
        }
        if (flags & 0x20000000) {
            model->mode = 4;
            if (!(flags & 0x4000000)) {
                model->scale[0] = 0.25f;
                model->scale[1] = 0.25f;
                model->scroll[0] = 0.0f;
                model->scroll[1] = 0.0f;
            }
        } else {
            model->mode = (flags & 0x10000000) ? 5 : 3;
        }
    } else {
        unsigned int other = flags & 0x10000000;
        if (!other && !(flags & 0x8000000)) {
            model->flags |= 0x40;
        }
        if (!(flags & 0x2000000)) {
            model->slot3(data_00251D6C, objects->buffer, data);
        } else {
            model->slot4(data_00251D6C, objects->buffer, data);
        }
        if (flags & 0x20000000) {
            model->mode = 1;
            if (!(flags & 0x4000000)) {
                model->scale[0] = 0.25f;
                model->scale[1] = 0.25f;
                model->scroll[0] = 0.0f;
                model->scroll[1] = 0.0f;
            }
        } else {
            model->mode = other ? 2 : 0;
        }
    }
    if (flags & 0x800) {
        model->texture = func_0004EAA0(1);
    } else if (flags & 0x400) {
        model->texture = func_0004EAA0(1);
    } else if (flags & 0x200) {
        model->texture = func_0004EAA0(1);
    } else if (flags & 0x100) {
        model->texture = func_0004EAA0(1);
    } else if (flags & 0x80) {
        model->texture = objects->textures[4];
    } else if (flags & 0x40) {
        model->texture = objects->textures[5];
    } else if (flags & 0x20) {
        model->texture = objects->textures[6];
    } else if (flags & 0x10) {
        model->texture = objects->textures[7];
    } else if (!(flags & 0x8000) && (flags & 0x4000000)) {
        model->texture = func_0004EAA0(0);
    }
}
