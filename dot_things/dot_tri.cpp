#include <iostream>
#include <raylib.h>
#include <cmath>

using namespace std;


class CameraController
{
public:
    Camera3D camera;

    float yaw;
    float pitch;
    float distance;

    CameraController(Vector3 target)
    {
        camera = { 0 };

        camera.position = { 0.0f, 5.0f, 10.0f };
        camera.target = target;
        camera.up = { 0.0f, 1.0f, 0.0f };
        camera.fovy = 45.0f;
        camera.projection = CAMERA_PERSPECTIVE;

        yaw = 0.0f;
        pitch = 20.0f;
        distance = 10.0f;
    }

    void Update(Vector3 target, float deltaTime)
    {
        // カメラを左右に回転
        if (IsKeyDown(KEY_LEFT))
            yaw += 60.0f * deltaTime;

        if (IsKeyDown(KEY_RIGHT))
            yaw -= 60.0f * deltaTime;

        // カメラを上下に回転
        if (IsKeyDown(KEY_UP))
            pitch += 60.0f * deltaTime;

        if (IsKeyDown(KEY_DOWN))
            pitch -= 60.0f * deltaTime;

        // カメラの上下角度を制限
        if (pitch > 80.0f)
            pitch = 80.0f;

        if (pitch < -80.0f)
            pitch = -80.0f;

        // 度をラジアンに変換
        float yawRad = yaw * DEG2RAD;
        float pitchRad = pitch * DEG2RAD;

        // カメラの位置を計算
        camera.position.x =
            target.x + cosf(pitchRad) * sinf(yawRad) * distance;

        camera.position.y =
            target.y + sinf(pitchRad) * distance;

        camera.position.z =
            target.z + cosf(pitchRad) * cosf(yawRad) * distance;

        camera.target = target;
    }


    Vector3 GetForward()
    {
        float yawRad = yaw * DEG2RAD;

        return Vector3{
            -sinf(yawRad),
            0.0f,
            -cosf(yawRad)
        };
    }


    Vector3 GetRight()
    {
        float yawRad = yaw * DEG2RAD;

        return Vector3{
            cosf(yawRad),
            0.0f,
            -sinf(yawRad)
        };
    }
};


class Point
{
public:
    Vector3 position;

    Point(float x, float y, float z)
    {
        position = { x, y, z };
    }


    void Draw()
    {
        DrawSphere(position, 0.05f, GREEN);
    }
};
class FlatTriangle;


class PlayerPoint : public Point
{
public:

    Vector3 plane_target = { 0.0f, 0.0f, 0.0f };
    bool tracing_plane = false;

    Vector3 tri_target = { 0.0f, 0.0f, 0.0f };
    bool tracing_tri = false;

    Vector3 trace_move = { 0.0f, 0.0f, 0.0f };


    PlayerPoint(float x, float y, float z)
        : Point(x, y, z)
    {
    }

    void TraceTriangle(
        FlatTriangle& tri,
        float speed,
        float deltaTime
    );

    // 点が三角形の「無限平面」の上にあるか判定
    bool CheckPlane(
        Vector3 A,
        Vector3 B,
        Vector3 C,
        float epsilon = 0.05f
    )
    {
        // 三角形の2辺
        Vector3 AB = {
            B.x - A.x,
            B.y - A.y,
            B.z - A.z
        };

        Vector3 AC = {
            C.x - A.x,
            C.y - A.y,
            C.z - A.z
        };


        // 外積から法線を求める
        Vector3 N = {
            AB.y * AC.z - AB.z * AC.y,
            AB.z * AC.x - AB.x * AC.z,
            AB.x * AC.y - AB.y * AC.x
        };


        // 法線の長さ
        float nLen =
            sqrtf(
                N.x * N.x +
                N.y * N.y +
                N.z * N.z
            );


        // 三角形がつぶれている場合
        if (nLen < 0.00001f)
            return false;


        // 法線を正規化
        N = {
            N.x / nLen,
            N.y / nLen,
            N.z / nLen
        };


        // Aからプレイヤーへのベクトル
        Vector3 AP = {
            position.x - A.x,
            position.y - A.y,
            position.z - A.z
        };


        // 点と平面の距離
        float distToPlane =
            AP.x * N.x +
            AP.y * N.y +
            AP.z * N.z;


        // 平面上にあるか
        return fabsf(distToPlane) <= epsilon;
    }

    // 点が3D三角形の内側にあるか判定
    bool CheckTri(
        Vector3 A,
        Vector3 B,
        Vector3 C
    )
    {
        Vector3 P = position;


        // 各辺のベクトル
        Vector3 AB = {
            B.x - A.x,
            B.y - A.y,
            B.z - A.z
        };

        Vector3 BC = {
            C.x - B.x,
            C.y - B.y,
            C.z - B.z
        };

        Vector3 CA = {
            A.x - C.x,
            A.y - C.y,
            A.z - C.z
        };


        // AからCへのベクトル
        Vector3 AC = {
            C.x - A.x,
            C.y - A.y,
            C.z - A.z
        };


        // 各頂点から点Pへのベクトル
        Vector3 AP = {
            P.x - A.x,
            P.y - A.y,
            P.z - A.z
        };

        Vector3 BP = {
            P.x - B.x,
            P.y - B.y,
            P.z - B.z
        };

        Vector3 CP = {
            P.x - C.x,
            P.y - C.y,
            P.z - C.z
        };


        // 各辺と点Pへのベクトルの外積
        Vector3 c1 = {
            AB.y * AP.z - AB.z * AP.y,
            AB.z * AP.x - AB.x * AP.z,
            AB.x * AP.y - AB.y * AP.x
        };

        Vector3 c2 = {
            BC.y * BP.z - BC.z * BP.y,
            BC.z * BP.x - BC.x * BP.z,
            BC.x * BP.y - BC.y * BP.x
        };

        Vector3 c3 = {
            CA.y * CP.z - CA.z * CP.y,
            CA.z * CP.x - CA.x * CP.z,
            CA.x * CP.y - CA.y * CP.x
        };


        // 三角形の法線
        //
        // AB × AC
        //
        Vector3 N = {
            AB.y * AC.z - AB.z * AC.y,
            AB.z * AC.x - AB.x * AC.z,
            AB.x * AC.y - AB.y * AC.x
        };


        // 各外積と法線の内積
        float dot1 =
            c1.x * N.x +
            c1.y * N.y +
            c1.z * N.z;

        float dot2 =
            c2.x * N.x +
            c2.y * N.y +
            c2.z * N.z;

        float dot3 =
            c3.x * N.x +
            c3.y * N.y +
            c3.z * N.z;


        // 3つとも同じ向きなら三角形の内側
        return (
            dot1 >= -0.001f &&
            dot2 >= -0.001f &&
            dot3 >= -0.001f
        );
    }

    // 点と三角形の衝突判定
    bool CheckTriangleCollision(
        const FlatTriangle& tri,
        float epsilon = 0.05f
    );


    void Update(
        CameraController& camera,
        float deltaTime
    )
    {
        if (IsKeyPressed(KEY_B))
        {
            position = {
                0.0f,
                1.0f,
                0.0f
            };
        }


        Vector3 forward = camera.GetForward();
        Vector3 right = camera.GetRight();

        Vector3 move = {
            0.0f,
            0.0f,
            0.0f
        };


        if (IsKeyDown(KEY_W))
        {
            move.x += forward.x;
            move.z += forward.z;
        }

        if (IsKeyDown(KEY_S))
        {
            move.x -= forward.x;
            move.z -= forward.z;
        }

        if (IsKeyDown(KEY_A))
        {
            move.x -= right.x;
            move.z -= right.z;
        }

        if (IsKeyDown(KEY_D))
        {
            move.x += right.x;
            move.z += right.z;
        }


        if (IsKeyDown(KEY_SPACE))
        {
            move.y += 1.0f;
        }

        if (
            IsKeyDown(KEY_LEFT_SHIFT) ||
            IsKeyDown(KEY_RIGHT_SHIFT)
        )
        {
            move.y -= 1.0f;
        }


        float length =
            sqrtf(
                move.x * move.x +
                move.y * move.y +
                move.z * move.z
            );


        if (length > 0.0f)
        {
            move.x /= length;
            move.y /= length;
            move.z /= length;
        }


        position.x +=
            move.x * 5.0f * deltaTime +
            trace_move.x;

        position.y +=
            move.y * 5.0f * deltaTime +
            trace_move.y;

        position.z +=
            move.z * 5.0f * deltaTime +
            trace_move.z;


        trace_move = {
            0.0f,
            0.0f,
            0.0f
        };
    }
};

// 厚みなし（完全な平面）の三角形
class FlatTriangle
{
public:

    Vector3 position;

    Vector3 p1;
    Vector3 p2;
    Vector3 p3;

    float theta_x = 0.0f;
    float theta_y = 0.0f;
    float theta_z = 0.0f;


    FlatTriangle(
        Vector3 pos,
        Vector3 point1,
        Vector3 point2,
        Vector3 point3
    )
    {
        position = pos;

        p1 = point1;
        p2 = point2;
        p3 = point3;
    }


    void Draw(
        Color color,
        Color wireColor
    )
    {
        float rx = theta_x * DEG2RAD;
        float ry = theta_y * DEG2RAD;
        float rz = theta_z * DEG2RAD;

        float cx = cosf(rx);
        float sx = sinf(rx);

        float cy = cosf(ry);
        float sy = sinf(ry);

        float cz = cosf(rz);
        float sz = sinf(rz);


        float R[3][3] = {

            {
                cz * cy,
                cz * sy * sx - sz * cx,
                cz * sy * cx + sz * sx
            },

            {
                sz * cy,
                sz * sy * sx + cz * cx,
                sz * sy * cx - cz * sx
            },

            {
                -sy,
                cy * sx,
                cy * cx
            }
        };


        auto TransformPoint = [&](Vector3 p)
        {
            return Vector3{

                R[0][0] * p.x +
                R[0][1] * p.y +
                R[0][2] * p.z +
                position.x,

                R[1][0] * p.x +
                R[1][1] * p.y +
                R[1][2] * p.z +
                position.y,

                R[2][0] * p.x +
                R[2][1] * p.y +
                R[2][2] * p.z +
                position.z
            };
        };


        Vector3 wp1 = TransformPoint(p1);
        Vector3 wp2 = TransformPoint(p2);
        Vector3 wp3 = TransformPoint(p3);


        // 表
        DrawTriangle3D(
            wp1,
            wp2,
            wp3,
            color
        );

        // 裏
        DrawTriangle3D(
            wp1,
            wp3,
            wp2,
            color
        );


        // 輪郭
        DrawLine3D(
            wp1,
            wp2,
            wireColor
        );

        DrawLine3D(
            wp2,
            wp3,
            wireColor
        );

        DrawLine3D(
            wp3,
            wp1,
            wireColor
        );
    }
};

// 点と三角形の衝突判定
bool PlayerPoint::CheckTriangleCollision(
    const FlatTriangle& tri,
    float epsilon
)
{
    float rx = tri.theta_x * DEG2RAD;
    float ry = tri.theta_y * DEG2RAD;
    float rz = tri.theta_z * DEG2RAD;


    float cx = cosf(rx);
    float sx = sinf(rx);

    float cy = cosf(ry);
    float sy = sinf(ry);

    float cz = cosf(rz);
    float sz = sinf(rz);


    float R[3][3] = {

        {
            cz * cy,
            cz * sy * sx - sz * cx,
            cz * sy * cx + sz * sx
        },

        {
            sz * cy,
            sz * sy * sx + cz * cx,
            sz * sy * cx - cz * sx
        },

        {
            -sy,
            cy * sx,
            cy * cx
        }
    };


    // ローカル座標をワールド座標に変換
    auto TransformPoint = [&](Vector3 p)
    {
        return Vector3{

            R[0][0] * p.x +
            R[0][1] * p.y +
            R[0][2] * p.z +
            tri.position.x,

            R[1][0] * p.x +
            R[1][1] * p.y +
            R[1][2] * p.z +
            tri.position.y,

            R[2][0] * p.x +
            R[2][1] * p.y +
            R[2][2] * p.z +
            tri.position.z
        };
    };


    Vector3 A = TransformPoint(tri.p1);
    Vector3 B = TransformPoint(tri.p2);
    Vector3 C = TransformPoint(tri.p3);


    // ① 点が三角形の平面上にあるか
    bool plane_bool =
        CheckPlane(
            A,
            B,
            C,
            epsilon
        );


    // ② 点が三角形の内側にあるか
    bool tri_bool =
        CheckTri(
            A,
            B,
            C
        );


    // ①と②の両方を満たせば接触
    return (
        plane_bool &&
        tri_bool
    );
}

// 三角形内のランダム点
static Vector3 GetRandomPointInTriangle(
    Vector3 p1,
    Vector3 p2,
    Vector3 p3
)
{
    float r1 =
        (float)GetRandomValue(0, 1000) / 1000.0f;

    float r2 =
        (float)GetRandomValue(0, 1000) / 1000.0f;


    if (r1 + r2 > 1.0f)
    {
        r1 = 1.0f - r1;
        r2 = 1.0f - r2;
    }


    return Vector3{

        p1.x +
            r1 * (p2.x - p1.x) +
            r2 * (p3.x - p1.x),

        0.0f,

        p1.z +
            r1 * (p2.z - p1.z) +
            r2 * (p3.z - p1.z)
    };
}

// 三角形追従関数
void PlayerPoint::TraceTriangle(
    FlatTriangle& tri,
    float speed,
    float deltaTime
)
{
    trace_move = {
        0.0f,
        0.0f,
        0.0f
    };


    if (!tracing_tri)
    {
        tri_target =
            GetRandomPointInTriangle(
                tri.p1,
                tri.p2,
                tri.p3
            );

        tracing_tri = true;
    }


    float rx = tri.theta_x * DEG2RAD;
    float ry = tri.theta_y * DEG2RAD;
    float rz = tri.theta_z * DEG2RAD;


    float cx = cosf(rx);
    float sx = sinf(rx);

    float cy = cosf(ry);
    float sy = sinf(ry);

    float cz = cosf(rz);
    float sz = sinf(rz);


    float R[3][3] = {

        {
            cz * cy,
            cz * sy * sx - sz * cx,
            cz * sy * cx + sz * sx
        },

        {
            sz * cy,
            sz * sy * sx + cz * cx,
            sz * sy * cx - cz * sx
        },

        {
            -sy,
            cy * sx,
            cy * cx
        }
    };


    Vector3 dis = {

        position.x - tri.position.x,
        position.y - tri.position.y,
        position.z - tri.position.z
    };


    // プレイヤーのローカル座標
    Vector3 local = {

        R[0][0] * dis.x +
        R[1][0] * dis.y +
        R[2][0] * dis.z,

        0.0f,

        R[0][2] * dis.x +
        R[1][2] * dis.y +
        R[2][2] * dis.z
    };


    Vector3 direction = {

        tri_target.x - local.x,
        0.0f,
        tri_target.z - local.z
    };


    float length =
        sqrtf(
            direction.x * direction.x +
            direction.z * direction.z
        );


    if (length < 0.05f)
    {
        tri_target =
            GetRandomPointInTriangle(
                tri.p1,
                tri.p2,
                tri.p3
            );

        return;
    }


    direction.x /= length;
    direction.z /= length;


    local.x += direction.x * speed * deltaTime;
    local.z += direction.z * speed * deltaTime;

    local.y = 0.0f;


    // ワールド座標へ戻す
    Vector3 traced_position = {

        tri.position.x +
            R[0][0] * local.x +
            R[0][2] * local.z,

        tri.position.y +
            R[1][0] * local.x +
            R[1][2] * local.z,

        tri.position.z +
            R[2][0] * local.x +
            R[2][2] * local.z
    };


    trace_move = {

        traced_position.x - position.x,
        traced_position.y - position.y,
        traced_position.z - position.z
    };
}

int main()
{
    const int screenWidth = 1280;
    const int screenHeight = 720;


    InitWindow(
        screenWidth,
        screenHeight,
        "3D Collision Learning"
    );


    PlayerPoint player(
        -6.0f,
        4.0f,
        -3.0f
    );

    PlayerPoint player2(
        7.0f,
        5.0f,
        4.0f
    );

    FlatTriangle tri1(
        { 0.0f, 1.0f, 0.0f },

        { -2.0f, 0.0f, -1.5f },

        { 2.0f, 0.0f, -1.5f },

        { 0.0f, 0.0f, 2.0f }
    );


    tri1.theta_y = 30.0f;
    tri1.theta_x = 15.0f;


    CameraController camera(
        player.position
    );


    SetTargetFPS(60);


    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();


        camera.Update(
            player.position,
            deltaTime
        );

        // Cキー：三角形をなぞる
        if (IsKeyDown(KEY_C))
        {
            player.TraceTriangle(
                tri1,
                2.0f,
                deltaTime
            );
        }

        // プレイヤー移動
        player.Update(
            camera,
            deltaTime
        );

        player2.Update(
            camera,
            deltaTime
        );

        // 三角形との衝突判定
        bool isCollidingWithTri =
            player.CheckTriangleCollision(
                tri1
            );

        if (isCollidingWithTri)
        {
            cout << "三角形と接触しました!" << endl;
        }


        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(
            camera.camera
        );


        // 地面
        DrawPlane(
            { 0.0f, 0.0f, 0.0f },
            { 30.0f, 30.0f },
            LIGHTGRAY
        );

        DrawGrid(
            30,
            1.0f
        );

        tri1.Draw(
            isCollidingWithTri
                ? RED
                : ORANGE,
            DARKGRAY
        );


        // プレイヤー
        player.Draw();
        player2.Draw();


        // 座標軸
        DrawLine3D(
            { 0.0f, 0.0f, 0.0f },
            { 5.0f, 0.0f, 0.0f },
            RED
        );

        DrawLine3D(
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 5.0f, 0.0f },
            GREEN
        );

        DrawLine3D(
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 5.0f },
            BLUE
        );


        EndMode3D();

        DrawText(
            "V : Trace tilted planes | C : Trace Triangle",
            20,
            20,
            20,
            BLACK
        );

        DrawText(
            "WASD : Move / SPACE / SHIFT : Move Y",
            20,
            45,
            20,
            BLACK
        );

        DrawText(
            "ARROW : Camera",
            20,
            70,
            20,
            BLACK
        );


        DrawText(
            TextFormat(
                "Player Position: X %.2f  Y %.2f  Z %.2f",
                player.position.x,
                player.position.y,
                player.position.z
            ),
            20,
            105,
            20,
            BLACK
        );


        if (isCollidingWithTri)
        {
            DrawText(
                "TRIANGLE COLLISION DETECTED!",
                20,
                135,
                20,
                RED
            );
        }


        EndDrawing();
    }


    CloseWindow();

    return 0;
}