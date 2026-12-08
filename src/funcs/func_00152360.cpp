extern "C" int __cdecl memcmp(const void *a, const void *b, unsigned int size);

struct Guid {
    unsigned long data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
};

extern const Guid data_001E1380;
extern const Guid data_001E1370;
extern const Guid data_001E1360;

// The base of the classes whose tables are at 0x1E1290, 0x1E1298, 0x1E12B8 and 0x1E12D8.
struct Object_001E1290 {
    virtual long __stdcall func_00152360(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall slot1();
};

// QueryInterface (slot 0): returns this with AddRef for the three supported GUIDs, else E_NOINTERFACE.
long __stdcall Object_001E1290::func_00152360(const void *iid, void **object)
{
    if (memcmp(iid, &data_001E1380, sizeof(Guid)) == 0) {
        *object = this;
        slot1();
        return 0;
    } else if (memcmp(iid, &data_001E1370, sizeof(Guid)) == 0) {
        *object = this;
        slot1();
        return 0;
    } else if (memcmp(iid, &data_001E1360, sizeof(Guid)) == 0) {
        *object = this;
        slot1();
        return 0;
    } else {
        *object = 0;
        return 0x80004002;
    }
}
