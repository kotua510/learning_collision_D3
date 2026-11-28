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

        camera.position = {
            0.0f,
            5.0f,
            10.0f
        };

        camera.target = target;

        camera.up = {
            0.0f,
            1.0f,
            0.0f
        };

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
        {
            yaw += 60.0f * deltaTime;
        }

        if (IsKeyDown(KEY_RIGHT))
        {
            yaw -= 60.0f * deltaTime;
        }


        // カメラを上下に回転
        if (IsKeyDown(KEY_UP))
        {
            pitch += 60.0f * deltaTime;
        }

        if (IsKeyDown(KEY_DOWN))
        {
            pitch -= 60.0f * deltaTime;
        }


        // カメラの上下角度を制限
        if (pitch > 80.0f)
        {
            pitch = 80.0f;
        }

        if (pitch < -80.0f)
        {
            pitch = -80.0f;
        }


        // 度をラジアンに変換
        float yawRad = yaw * DEG2RAD;
        float pitchRad = pitch * DEG2RAD;


        // カメラの位置を計算
        camera.position.x =
            target.x +
            cosf(pitchRad) *
            sinf(yawRad) *
            distance;

        camera.position.y =
            target.y +
            sinf(pitchRad) *
            distance;

        camera.position.z =
            target.z +
            cosf(pitchRad) *
            cosf(yawRad) *
            distance;


        // カメラが点を見る
        camera.target = target;
    }


    Vector3 GetForward()
    {
        float yawRad = yaw * DEG2RAD;

        Vector3 forward = {
            -sinf(yawRad),
            0.0f,
            -cosf(yawRad)
        };

        return forward;
    }


    Vector3 GetRight()
    {
        float yawRad = yaw * DEG2RAD;

        Vector3 right = {
            cosf(yawRad),
            0.0f,
            -sinf(yawRad)
        };

        return right;
    }
};


class Point
{
public:
    Vector3 position;


    Point(float x, float y, float z)
    {
        position = {
            x,
            y,
            z
        };
    }


    void Draw()
    {
        // 点を小さな球として表示
        // あくまで表示用
        DrawSphere(
            position,
            0.05f,
            GREEN
        );
    }
};





class PlayerPoint : public Point
{
public:

    PlayerPoint(float x, float y, float z)
        : Point(x, y, z)
    {
    }


void ChackBox(Vector3 b_posi, float theta_x, float theta_y, float theta_z,Vector3 b_size)
{
    // 箱の中心から点までのベクトル
    Vector3 dis = {
        position.x - b_posi.x,
        position.y - b_posi.y,
        position.z - b_posi.z
    };

    // 度 → ラジアン
    theta_x *= DEG2RAD;
    theta_y *= DEG2RAD;
    theta_z *= DEG2RAD;

    // 各角度のsin, cos
    float cx = cosf(theta_x);
    float sx = sinf(theta_x);

    float cy = cosf(theta_y);
    float sy = sinf(theta_y);

    float cz = cosf(theta_z);
    float sz = sinf(theta_z);

    // 回転行列 R = Rz * Ry * Rx
    float R[3][3] = {
        {cz * cy,  cz * sy * sx - sz * cx,  cz * sy * cx + sz * sx},
        {sz * cy,  sz * sy * sx + cz * cx,  sz * sy * cx - cz * sx},
        {-sy,      cy * sx,                 cy * cx}
    };

    // 箱自身のX軸
    Vector3 u = {
        R[0][0],
        R[1][0],
        R[2][0]
    };

    // 箱自身のY軸
    Vector3 v = {
        R[0][1],
        R[1][1],
        R[2][1]
    };

    // 箱自身のZ軸
    Vector3 w = {
        R[0][2],
        R[1][2],
        R[2][2]
    };

    float x = (dis.x * u.x) + (dis.y * u.y) + (dis.z * u.z);
    float y = (dis.x * v.x) + (dis.y * v.y) + (dis.z * v.z);
    float z = (dis.x * w.x) + (dis.y * w.y) + (dis.z * w.z);

    if (fabsf(x) <= b_size.x / 2.0f &&
    fabsf(y) <= b_size.y / 2.0f &&
    fabsf(z) <= b_size.z / 2.0f)
{
    cout << "箱と衝突しました!" << endl;
}

}


    void Update(CameraController& camera, float deltaTime)
    {
        if (IsKeyDown(KEY_LEFT_CONTROL) ||
            IsKeyDown(KEY_RIGHT_CONTROL))

        // Bキーで位置をリセット
        if (IsKeyPressed(KEY_B))
        {
            position = {
                0.0f,
                1.0f,
                0.0f
            };
        }


        // カメラ基準の前方向
        Vector3 forward = camera.GetForward();

        // カメラ基準の右方向
        Vector3 right = camera.GetRight();


        // 移動方向
        Vector3 move = {
            0.0f,
            0.0f,
            0.0f
        };


        // W：カメラの正面方向
        if (IsKeyDown(KEY_W))
        {
            move.x += forward.x;
            move.z += forward.z;
        }


        // S：カメラの後ろ方向
        if (IsKeyDown(KEY_S))
        {
            move.x -= forward.x;
            move.z -= forward.z;
        }


        // A：カメラから見て左
        if (IsKeyDown(KEY_A))
        {
            move.x -= right.x;
            move.z -= right.z;
        }


        // D：カメラから見て右
        if (IsKeyDown(KEY_D))
        {
            move.x += right.x;
            move.z += right.z;
        }


        // Space：上方向
        if (IsKeyDown(KEY_SPACE))
        {
            move.y += 1.0f;
        }


        // Shift：下方向
        if (IsKeyDown(KEY_LEFT_SHIFT) ||
            IsKeyDown(KEY_RIGHT_SHIFT))
        {
            move.y -= 1.0f;
        }


        // 移動ベクトルを正規化
        float length = sqrtf(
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


        // 点を移動
        position.x +=
            move.x * 5.0f * deltaTime;

        position.y +=
            move.y * 5.0f * deltaTime;

        position.z +=
            move.z * 5.0f * deltaTime;
    }
};


class Box
{
public:
    Vector3 position;
    Vector3 size;
    float theta_x = 30.0f, theta_y = 20.0f, theta_z = 50.0f;


    Box(Vector3 position, Vector3 size)
    {
        this->position = position;
        this->size = size;
    }


    void Draw(Color color, Color wireColor)
{
    // 度 → ラジアン
    float tx = theta_x * DEG2RAD;
    float ty = theta_y * DEG2RAD;
    float tz = theta_z * DEG2RAD;

    // 各角度のsin, cos
    float cx = cosf(tx);
    float sx = sinf(tx);

    float cy = cosf(ty);
    float sy = sinf(ty);

    float cz = cosf(tz);
    float sz = sinf(tz);

    // 回転行列 R = Rz * Ry * Rx
    float R[3][3] = {
        {cz * cy,  cz * sy * sx - sz * cx,  cz * sy * cx + sz * sx},
        {sz * cy,  sz * sy * sx + cz * cx,  sz * sy * cx - cz * sx},
        {-sy,      cy * sx,                 cy * cx}
    };

    // 箱自身のX軸
    Vector3 u = {
        R[0][0],
        R[1][0],
        R[2][0]
    };

    // 箱自身のY軸
    Vector3 v = {
        R[0][1],
        R[1][1],
        R[2][1]
    };

    // 箱自身のZ軸
    Vector3 w = {
        R[0][2],
        R[1][2],
        R[2][2]
    };

    // 箱の半分のサイズ
    float hx = size.x / 2.0f;
    float hy = size.y / 2.0f;
    float hz = size.z / 2.0f;

    // 8頂点を計算
    Vector3 p000 = {
        position.x - u.x * hx - v.x * hy - w.x * hz,
        position.y - u.y * hx - v.y * hy - w.y * hz,
        position.z - u.z * hx - v.z * hy - w.z * hz
    };

    Vector3 p100 = {
        position.x + u.x * hx - v.x * hy - w.x * hz,
        position.y + u.y * hx - v.y * hy - w.y * hz,
        position.z + u.z * hx - v.z * hy - w.z * hz
    };

    Vector3 p010 = {
        position.x - u.x * hx + v.x * hy - w.x * hz,
        position.y - u.y * hx + v.y * hy - w.y * hz,
        position.z - u.z * hx + v.z * hy - w.z * hz
    };

    Vector3 p110 = {
        position.x + u.x * hx + v.x * hy - w.x * hz,
        position.y + u.y * hx + v.y * hy - w.y * hz,
        position.z + u.z * hx + v.z * hy - w.z * hz
    };

    Vector3 p001 = {
        position.x - u.x * hx - v.x * hy + w.x * hz,
        position.y - u.y * hx - v.y * hy + w.y * hz,
        position.z - u.z * hx - v.z * hy + w.z * hz
    };

    Vector3 p101 = {
        position.x + u.x * hx - v.x * hy + w.x * hz,
        position.y + u.y * hx - v.y * hy + w.y * hz,
        position.z + u.z * hx - v.z * hy + w.z * hz
    };

    Vector3 p011 = {
        position.x - u.x * hx + v.x * hy + w.x * hz,
        position.y - u.y * hx + v.y * hy + w.y * hz,
        position.z - u.z * hx + v.z * hy + w.z * hz
    };

    Vector3 p111 = {
        position.x + u.x * hx + v.x * hy + w.x * hz,
        position.y + u.y * hx + v.y * hy + w.y * hz,
        position.z + u.z * hx + v.z * hy + w.z * hz
    };

    // 面を描画
    DrawTriangle3D(p000, p100, p110, color);
    DrawTriangle3D(p000, p110, p010, color);

    DrawTriangle3D(p001, p011, p111, color);
    DrawTriangle3D(p001, p111, p101, color);

    DrawTriangle3D(p000, p010, p011, color);
    DrawTriangle3D(p000, p011, p001, color);

    DrawTriangle3D(p100, p101, p111, color);
    DrawTriangle3D(p100, p111, p110, color);

    DrawTriangle3D(p000, p001, p101, color);
    DrawTriangle3D(p000, p101, p100, color);

    DrawTriangle3D(p010, p110, p111, color);
    DrawTriangle3D(p010, p111, p011, color);

    // ワイヤーフレーム
    DrawLine3D(p000, p100, wireColor);
    DrawLine3D(p100, p110, wireColor);
    DrawLine3D(p110, p010, wireColor);
    DrawLine3D(p010, p000, wireColor);

    DrawLine3D(p001, p101, wireColor);
    DrawLine3D(p101, p111, wireColor);
    DrawLine3D(p111, p011, wireColor);
    DrawLine3D(p011, p001, wireColor);

    DrawLine3D(p000, p001, wireColor);
    DrawLine3D(p100, p101, wireColor);
    DrawLine3D(p110, p111, wireColor);
    DrawLine3D(p010, p011, wireColor);
}
};


int main()
{
    const int screenWidth = 1280;
    const int screenHeight = 720;


    InitWindow(
        screenWidth,
        screenHeight,
        "3D Collision Learning"
    );


    // 自分の点
    PlayerPoint player(
        0.0f,
        1.0f,
        0.0f
    );


    // 直方体
    Box box1(
        { 5.0f, 1.0f, 0.0f },
        { 2.0f, 2.0f, 2.0f }
    );


    Box box2(
        { -5.0f, 1.5f, 3.0f },
        { 3.0f, 3.0f, 2.0f }
    );


    // カメラ
    CameraController camera(
        player.position
    );


    SetTargetFPS(60);


    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();


        // カメラを更新
        camera.Update(
            player.position,
            deltaTime
        );


        // 自分の点を更新
        player.Update(
            camera,
            deltaTime
        );


        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera.camera);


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


        // 直方体
        box1.Draw(
            BLUE,
            DARKBLUE
        );

        box2.Draw(
            RED,
            MAROON
        );


        // 自分の点
        player.Draw();
        player.ChackBox(box1.position, box1.theta_x, box1.theta_y,box1.theta_z, 
                            box1.size);

        player.ChackBox(box2.position, box2.theta_x, box2.theta_y,box2.theta_z, 
                            box2.size);


        // X軸
        DrawLine3D(
            { 0.0f, 0.0f, 0.0f },
            { 5.0f, 0.0f, 0.0f },
            RED
        );


        // Y軸
        DrawLine3D(
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 5.0f, 0.0f },
            GREEN
        );


        // Z軸
        DrawLine3D(
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 5.0f },
            BLUE
        );


        EndMode3D();


        // 操作説明
        DrawText(
            "WASD : Move",
            20,
            20,
            20,
            BLACK
        );

        DrawText(
            "SPACE / SHIFT : Move Y",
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


        // 自分の点の座標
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


        EndDrawing();
    }


    CloseWindow();

    return 0;
}