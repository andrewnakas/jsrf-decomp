struct Guid;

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

// The class whose table is at 0x1E3828: a DirectInput8 device (0x480 bytes).
struct Object_001E3828 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual long __stdcall func_001678F0(const Guid &property, const PropertyHeader *header);

    char unknown_04[0x10];
    void *device;
    char unknown_18[8];
    unsigned long objectCount;
    DeviceObject_001678F0 *objects;
    char unknown_28[0x34c];
    Axis_001678F0 axes[8];
    char unknown_3f4[0x88];
    short pair[2];
};

// Slot 6, SetProperty: the range (property 4, by device, id or offset), the dead zone (property 5, the same) of
// the axes, or the pair of the property at 0x1E1874 (both values scaled from 0..10000 to 0..0xffff).
// DIERR_NOTINITIALIZED without a device, E_INVALIDARG for a bad header, property or block, 0x80070002 when the
// object is not found.
long __stdcall Object_001E3828::func_001678F0(const Guid &property, const PropertyHeader *header)
{
    if (device) {
        if (header->headerSize == sizeof(PropertyHeader)) {
            if (&property == (const Guid *)4 && header->size == sizeof(PropertyRange)) {
                const PropertyRange *range = (const PropertyRange *)header;
                if (range->max < range->min)
                    return 0x80070057;
                if (header->how == 0) {
                    if (header->object != 0)
                        return 0x80070057;
                    for (int i = 0; i < 8; i++) {
                        axes[i].min = range->min;
                        axes[i].max = range->max;
                    }
                    return 0;
                }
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
                        axis->min = range->min;
                        axis->max = range->max;
                        return 0;
                    }
                    return 0x80070002;
                }
                if (header->how == 1) {
                    long result = 0x80070002;
                    unsigned long i = 0;
                    for (Axis_001678F0 *axis = axes; i < 8; i++, axis++) {
                        if (axis->object->offset == header->object) {
                            axis->min = range->min;
                            axis->max = range->max;
                            result = 0;
                            break;
                        }
                    }
                    return result;
                }
                return 0x80070057;
            }
            if (&property == (const Guid *)5 && header->size == sizeof(PropertyValue)) {
                const PropertyValue *value = (const PropertyValue *)header;
                if (header->how == 0) {
                    if (header->object != 0)
                        return 0x80070057;
                    for (int i = 0; i < 8; i++)
                        axes[i].deadZone = value->value;
                    return 0;
                }
                if (header->how == 2) {
                    DeviceObject_001678F0 *object = 0;
                    for (unsigned long i = 0; i < objectCount; i++) {
                        if (objects[i].id == header->object) {
                            object = &objects[i];
                            break;
                        }
                    }
                    if (object && (unsigned char)object->type == 3) {
                        axes[(unsigned short)(object->type >> 8)].deadZone = value->value;
                        return 0;
                    }
                    return 0x80070002;
                }
                if (header->how == 1) {
                    long result = 0x80070002;
                    unsigned long i = 0;
                    for (Axis_001678F0 *axis = axes; i < 8; i++, axis++) {
                        if (axis->object->offset == header->object) {
                            axis->deadZone = value->value;
                            result = 0;
                            break;
                        }
                    }
                    return result;
                }
                return 0x80070057;
            }
            if (&property == (const Guid *)&data_001E1874 && header->size == sizeof(PropertyRange)) {
                const PropertyRange *range = (const PropertyRange *)header;
                pair[0] = (short)(range->min * 0xffff / 10000);
                pair[1] = (short)(range->max * 0xffff / 10000);
                return 0;
            }
        }
        return 0x80070057;
    }
    return 0x800401F0;
}
