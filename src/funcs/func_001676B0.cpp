// The header of a property block (0x10 bytes): the block's size, the header's, which object and how it is named.
struct PropertyHeader {
    unsigned long size;
    unsigned long headerSize;
    unsigned long object;
    unsigned long how;
};

// A property with one value (0x14 bytes).
struct PropertyValue {
    PropertyHeader header;
    unsigned long value;
};

// A property with two values (0x18 bytes): a range, or the pair of the property at 0x1E1874.
struct PropertyRange {
    PropertyHeader header;
    long min;
    long max;
};

// One of the device's objects (0x13c bytes): its id and its type (low byte the kind, 3 for an axis, then the
// axis index).
struct DeviceObject_001678F0 {
    char unknown_00[0x14];
    unsigned long id;
    unsigned long type;
    char unknown_1c[0x120];
};

// Where an object sits in the data format.
struct FormatObject_001678F0 {
    char unknown_00[0x14];
    unsigned long offset;
};

// The setting of one of the eight axes: its format object, its range and its dead zone.
struct Axis_001678F0 {
    FormatObject_001678F0 *object;
    long min;
    long max;
    unsigned long deadZone;
};

struct Guid_00067220 {
    unsigned int data[4];
};

// The property at 0x1E1874.
extern const Guid_00067220 data_001E1874;

// The class whose table is at 0x1E3828 (0x480 bytes).
struct Object_001E3828 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual long __stdcall func_001676B0(void *argument1, void *argument2);

    char unknown_04[0x10];
    void *device;
    char unknown_18[8];
    unsigned long objectCount;
    DeviceObject_001678F0 *objects;
    char unknown_28[0x34c];
    Axis_001678F0 axes[8];
    char unknown_3f4[0x88];
    unsigned short pair[2];
};

// Slot 5: reads the range (property 4, by id or offset), dead zone (property 5, by id or offset) of an axis,
// or the pair of the property at 0x1E1874 (scaled from 0..0xffff to 0..10000).
long __stdcall Object_001E3828::func_001676B0(void *argument1, void *argument2)
{
    if (device) {
        PropertyHeader *header = (PropertyHeader *)argument2;
        if (header->headerSize == sizeof(PropertyHeader)) {
            if (argument1 == (void *)4 && header->size == sizeof(PropertyRange)) {
                PropertyRange *range = (PropertyRange *)header;
                if (header->how == 0)
                    return 0x80070057;
                if (header->how == 2) {
                    DeviceObject_001678F0 *object = 0;
                    for (unsigned long i = 0; i < objectCount; i++) {
                        if (objects[i].id == header->object) {
                            object = &objects[i];
                            break;
                        }
                    }
                    if (object && (unsigned char)object->type == 3) {
                        Axis_001678F0 *axis = &axes[(unsigned short)(object->type >> 8)];
                        range->min = axis->min;
                        range->max = axis->max;
                        return 0;
                    }
                    return 0x80070002;
                }
                if (header->how == 1) {
                    unsigned long offset = header->object;
                    long result = 0x80070002;
                    unsigned long i = 0;
                    for (Axis_001678F0 *axis = axes; i < 8; i++, axis++) {
                        if (axis->object->offset == offset) {
                            range->min = axis->min;
                            range->max = axis->max;
                            result = 0;
                            break;
                        }
                    }
                    return result;
                }
                return 0x80070057;
            }
            if (argument1 == (void *)5 && header->size == sizeof(PropertyValue)) {
                PropertyValue *value = (PropertyValue *)header;
                if (header->how == 0)
                    return 0x80070057;
                if (header->how == 2) {
                    DeviceObject_001678F0 *object = 0;
                    for (unsigned long i = 0; i < objectCount; i++) {
                        if (objects[i].id == header->object) {
                            object = &objects[i];
                            break;
                        }
                    }
                    if (object && (unsigned char)object->type == 3) {
                        value->value = axes[(unsigned short)(object->type >> 8)].deadZone;
                        return 0;
                    }
                    return 0x80070002;
                }
                if (header->how == 1) {
                    unsigned long offset = header->object;
                    long result = 0x80070002;
                    unsigned long i = 0;
                    for (Axis_001678F0 *axis = axes; i < 8; i++, axis++) {
                        if (axis->object->offset == offset) {
                            value->value = axis->deadZone;
                            result = 0;
                            break;
                        }
                    }
                    return result;
                }
                return 0x80070057;
            }
            if (argument1 == (void *)&data_001E1874 && header->size == sizeof(PropertyRange)) {
                PropertyRange *range = (PropertyRange *)header;
                range->min = pair[0] * 10000 / 0xffff;
                range->max = pair[1] * 10000 / 0xffff;
                return 0;
            }
        }
        return 0x80070057;
    }
    return 0x800401F0;
}
