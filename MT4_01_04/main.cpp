#include <Novice.h>
#include <cmath>
#include <cstring>

const char kWindowTitle[] = "LC1C_24_マキノハルト_タイトル";

constexpr float kPi = 3.14159265358979323846f;

struct Vector3 {
    float x, y, z;
};

struct Matrix4x4 {
    float m[4][4];
};

struct Quaternion {
    float x, y, z, w;
};

float Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vector3 Cross(const Vector3& a, const Vector3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

float Length(const Vector3& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vector3 Normalize(const Vector3& v) {
    float len = Length(v);
    return { v.x / len, v.y / len, v.z / len };
}

Vector3 Transform(const Vector3& v, const Matrix4x4& m) {
    Vector3 result{};
    result.x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + 1.0f * m.m[3][0];
    result.y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + 1.0f * m.m[3][1];
    result.z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + 1.0f * m.m[3][2];
    float w = v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + 1.0f * m.m[3][3];

    if (w != 0.0f) {
        result.x /= w;
        result.y /= w;
        result.z /= w;
    }
    return result;
}

Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle) {
    Vector3 n = Normalize(axis);

    float half = angle * 0.5f;
    float s = std::sinf(half);
    float c = std::cosf(half);

    Quaternion q;
    q.x = n.x * s;
    q.y = n.y * s;
    q.z = n.z * s;
    q.w = c;
    return q;
}

Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion) {
    Vector3 qv{ quaternion.x, quaternion.y, quaternion.z };

    Vector3 t = Cross(qv, vector);
    t.x *= 2.0f;
    t.y *= 2.0f;
    t.z *= 2.0f;

    Vector3 c = Cross(qv, t);

    Vector3 result;
    result.x = vector.x + quaternion.w * t.x + c.x;
    result.y = vector.y + quaternion.w * t.y + c.y;
    result.z = vector.z + quaternion.w * t.z + c.z;

    return result;
}

Matrix4x4 MakeRotateMatrix(const Quaternion& q) {
    Matrix4x4 m{};

    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float yz = q.y * q.z;
    float wx = q.w * q.x;
    float wy = q.w * q.y;
    float wz = q.w * q.z;

    m.m[0][0] = 1.0f - 2.0f * (yy + zz);
    m.m[0][1] = 2.0f * (xy + wz);
    m.m[0][2] = 2.0f * (xz - wy);
    m.m[0][3] = 0.0f;

    m.m[1][0] = 2.0f * (xy - wz);
    m.m[1][1] = 1.0f - 2.0f * (xx + zz);
    m.m[1][2] = 2.0f * (yz + wx);
    m.m[1][3] = 0.0f;

    m.m[2][0] = 2.0f * (xz + wy);
    m.m[2][1] = 2.0f * (yz - wx);
    m.m[2][2] = 1.0f - 2.0f * (xx + yy);
    m.m[2][3] = 0.0f;

    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    m.m[3][3] = 1.0f;

    return m;
}

void QuaternionScreenPrintf(int x, int y, const Quaternion& q, const char* label) {
    Novice::ScreenPrintf(x, y, "%6.2f %6.2f %6.2f %6.2f : %s", q.x, q.y, q.z, q.w, label);
}

void VectorScreenPrintf(int x, int y, const Vector3& v, const char* label) {
    Novice::ScreenPrintf(x, y, "%6.2f %6.2f %6.2f : %s", v.x, v.y, v.z, label);
}

void MatrixScreenPrintf(int x, int y, const Matrix4x4& m, const char* label) {
    Novice::ScreenPrintf(x, y, "%s", label);
    for (int r = 0; r < 4; r++) {
        Novice::ScreenPrintf(x, y + 20 * (r + 1),
            "%6.3f %6.3f %6.3f %6.3f",
            m.m[r][0], m.m[r][1], m.m[r][2], m.m[r][3]);
    }
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    Novice::Initialize(kWindowTitle, 1280, 720);

    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    const int kRowHeight = 20;

    Vector3 axis = { 1.0f, 0.4f, -0.2f };
    float angle = 0.45f;

    Vector3 pointY = { 2.1f, -0.9f, 1.3f };

    while (Novice::ProcessMessage() == 0) {
        Novice::BeginFrame();

        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        ///
        /// ↓更新処理ここから
        ///

        Quaternion rotation = MakeRotateAxisAngleQuaternion(Normalize(axis), angle);
        Matrix4x4 rotateMatrix = MakeRotateMatrix(rotation);

        Vector3 rotateByQuaternion = RotateVector(pointY, rotation);
        Vector3 rotateByMatrix = Transform(pointY, rotateMatrix);

        ///
        /// ↑更新処理ここまで
        ///

        ///
        /// ↓描画処理ここから
        ///

        QuaternionScreenPrintf(0, kRowHeight * 0, rotation, "rotation");
        MatrixScreenPrintf(0, kRowHeight * 1, rotateMatrix, "rotateMatrix");

        VectorScreenPrintf(0, kRowHeight * 6, rotateByQuaternion, "rotateByQuaternion");
        VectorScreenPrintf(0, kRowHeight * 7, rotateByMatrix, "rotateByMatrix");

        ///
        /// ↑描画処理ここまで
        ///

        Novice::EndFrame();

        if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
            break;
        }
    }

    Novice::Finalize();
    return 0;
}
