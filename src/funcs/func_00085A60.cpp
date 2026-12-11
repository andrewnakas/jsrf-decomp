struct Vector3 {
    float x;
    float y;
    float z;
};

struct Rotation_000D2B90 {
    Vector3 axis;
    int angle;
};

struct Motion_00085F80 {
    float speed;
    float lift;
    float fall;
    int turn;
    float unknown_10;
};

struct Object_000A1C50 {
    char unknown_0000[0xca4];
    Vector3 position;
};

struct Object_00086060 {
    char unknown_000[0x48];
    Vector3 start;
    Vector3 end;
    char unknown_060[0xc];
    Vector3 direction;
    char unknown_078[0xc];
    float speed;
    float lift;
    char unknown_08c[0x10];
    unsigned int flags;
    char unknown_0a0[4];
    Motion_00085F80 *motion;

    void func_00085A60(Object_000A1C50 *player);
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC70(Rotation_000D2B90 *rotation);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
void __fastcall func_0014C500(Vector3 *vector, const Vector3 *other);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);
int func_0014C7A0(float cosine);
float func_0014C7F0(float value);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

// Steers Object_00086060 toward the player: when flag 8 is clear, turns in 3D toward 15 units above the player's
// position and advances along direction by speed; when flag 8 is set (rising), turns horizontally, advances by
// speed and lift, subtracts motion->fall from lift, and clears flag 8 when lift <= 0.
void Object_00086060::func_00085A60(Object_000A1C50 *player)
{
    Vector3 way;
    Rotation_000D2B90 rotation;
    if (!(flags & 8)) {
        way = player->position;
        way.y += 15.0f;
        func_0014C500(&way, &start);
        if (func_0014C460(&way, &way) > 0.0f) {
            float cosine = func_0014C800(&way, &direction);
            if (func_0014C7F0(cosine) < 0.999f) {
                func_0014C3B0(&rotation.axis, &direction, &way);
                func_0014C410(&rotation.axis, &rotation.axis);
                int angle = func_0014C7A0(cosine) & 0xffff;
                int turn = motion->turn;
                if ((short)angle > turn) {
                    rotation.angle = motion->turn;
                } else {
                    rotation.angle = (short)angle < -motion->turn ? -motion->turn : angle;
                }
                func_001BA9C0();
                func_001BAC70(&rotation);
                func_001BAC00(&direction, &direction);
                func_001BAA50();
            }
        }
        func_0014C730(&end, &direction, speed);
    } else {
        func_0014C4C0(&way, &player->position, &start);
        way.y = 0.0f;
        if (func_0014C460(&way, &way) > 0.0f) {
            float cosine = func_0014C800(&way, &direction);
            if (func_0014C7F0(cosine) < 0.999f) {
                func_0014C3B0(&rotation.axis, &direction, &way);
                int angle = func_0014C7A0(cosine) & 0xffff;
                if ((short)angle > motion->turn) {
                    rotation.angle = motion->turn;
                } else {
                    rotation.angle = (short)angle < -motion->turn ? -motion->turn : angle;
                }
                func_001BA9C0();
                func_001BAC70(&rotation);
                func_001BAC00(&direction, &direction);
                func_001BAA50();
            } else if (cosine < 0.0f) {
                rotation.axis.x = 0.0f;
                rotation.axis.y = 1.0f;
                rotation.axis.z = 0.0f;
                rotation.angle = motion->turn;
                func_001BA9C0();
                func_001BAC70(&rotation);
                func_001BAC00(&direction, &direction);
                func_001BAA50();
            }
        }
        end.x += direction.x * speed;
        float y = end.y;
        end.z += direction.z * speed;
        end.y = y + lift;
        lift -= motion->fall;
        if (lift <= 0.0f) {
            flags &= ~8;
        }
    }
}
