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


    void Update(
        Vector3 target,
        float deltaTime
    )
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
            target.x
            + cosf(pitchRad)
            * sinf(yawRad)
            * distance;

        camera.position.y =
            target.y
            + sinf(pitchRad)
            * distance;

        camera.position.z =
            target.z
            + cosf(pitchRad)
            * cosf(yawRad)
            * distance;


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
        position = {
            x,
            y,
            z
        };
    }


    void Draw()
    {
        DrawSphere(
            position,
            0.05f,
            GREEN
        );
    }
};

class Sphere
{
public:
    Vector3 position;
    float radius;


    Sphere(
        Vector3 position,
        float radius
    )
    {
        this->position = position;
        this->radius = radius;
    }


    void Draw()
    {
        DrawSphere(
            position,
            radius,
            BLACK
        );
    }
};

class Plane{
public:
    Vector3 position;
    float width;
    float depth;

    Plane(Vector3 pos, float w, float d){
        position = pos;
        width = w;
        depth = d;
    }

    void Draw(){
        DrawPlane(
            position,
            Vector2{width, depth},
            LIGHTGRAY
        );

        // 外枠
        Vector3 p1 = {
            position.x - width / 2,
            position.y,
            position.z - depth / 2
        };

        Vector3 p2 = {
            position.x + width / 2,
            position.y,
            position.z - depth / 2
        };

        Vector3 p3 = {
            position.x + width / 2,
            position.y,
            position.z + depth / 2
        };

        Vector3 p4 = {
            position.x - width / 2,
            position.y,
            position.z + depth / 2
        };

        DrawLine3D(p1, p2, BLACK);
        DrawLine3D(p2, p3, BLACK);
        DrawLine3D(p3, p4, BLACK);
        DrawLine3D(p4, p1, BLACK);
    }
};

class PlayerPoint : public Point
{
public:

    PlayerPoint(
        float x,
        float y,
        float z
    )
        : Point(x, y, z)
    {
    }

    void CheakBall(
        float cx,
        float cy,
        float cz,
        float radius
    )
    {
        float d;

        d = pow(
            (
                pow(position.x - cx, 2)
                + pow(position.y - cy, 2)
                + pow(position.z - cz, 2)
            ),
            0.5
        );


        if (d <= radius)
        {
            cout << "----------------------" << endl;
            cout << "球との衝突を検知しました!" << endl;
        }
    }

    void Update(
        CameraController& camera,
        float deltaTime
    )
    {
        // Bキーで初期位置に戻す
        if (IsKeyPressed(KEY_B))
        {
            position = {
                0.0f,
                1.0f,
                0.0f
            };
        }


        Vector3 forward =
            camera.GetForward();

        Vector3 right =
            camera.GetRight();


        Vector3 move = {
            0.0f,
            0.0f,
            0.0f
        };


        // 前
        if (IsKeyDown(KEY_W))
        {
            move.x += forward.x;
            move.z += forward.z;
        }


        // 後ろ
        if (IsKeyDown(KEY_S))
        {
            move.x -= forward.x;
            move.z -= forward.z;
        }


        // 左
        if (IsKeyDown(KEY_A))
        {
            move.x -= right.x;
            move.z -= right.z;
        }


        // 右
        if (IsKeyDown(KEY_D))
        {
            move.x += right.x;
            move.z += right.z;
        }


        // 上
        if (IsKeyDown(KEY_SPACE))
        {
            move.y += 1.0f;
        }


        // 下
        if (
            IsKeyDown(KEY_LEFT_SHIFT)
            ||
            IsKeyDown(KEY_RIGHT_SHIFT)
        )
        {
            move.y -= 1.0f;
        }


        // 移動ベクトルを正規化
        float length =
            sqrtf(
                move.x * move.x
                + move.y * move.y
                + move.z * move.z
            );


        if (length > 0.0f)
        {
            move.x /= length;
            move.y /= length;
            move.z /= length;
        }


        // 移動
        position.x +=
            move.x * 5.0f * deltaTime;

        position.y +=
            move.y * 5.0f * deltaTime;

        position.z +=
            move.z * 5.0f * deltaTime;
    }
};

int main()
{
    InitWindow(
        1280,
        720,
        "3D Collision Learning"
    );

    SetTargetFPS(60);

    Plane plane(
    Vector3{0, 0, 0},
    20,
    20
);

    PlayerPoint player(
        0.0f,
        1.0f,
        0.0f
    );

    Sphere sphere(
        {
            -2.0f,
            4.0f,
            -3.0f
        },
        2.0f
    );

    CameraController camera(
        player.position
    );

    while (!WindowShouldClose())
    {
        float deltaTime =
            GetFrameTime();


        // プレイヤー更新
        player.Update(
            camera,
            deltaTime
        );


        // カメラ更新
        camera.Update(
            player.position,
            deltaTime
        );


        player.CheakBall(
            sphere.position.x,
            sphere.position.y,
            sphere.position.z,
            sphere.radius
        );


        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera.camera);


        // プレイヤー
        player.Draw();


        plane.Draw();

        // 球
        sphere.Draw();


        // 座標軸
        DrawLine3D(
            { -10.0f, 0.0f, 0.0f },
            { 10.0f, 0.0f, 0.0f },
            RED
        );

        DrawLine3D(
            { 0.0f, -10.0f, 0.0f },
            { 0.0f, 10.0f, 0.0f },
            GREEN
        );

        DrawLine3D(
            { 0.0f, 0.0f, -10.0f },
            { 0.0f, 0.0f, 10.0f },
            BLUE
        );


        EndMode3D();


        DrawText(
            "WASD: Move",
            20,
            20,
            20,
            BLACK
        );

        DrawText(
            "SPACE: Up",
            20,
            45,
            20,
            BLACK
        );

        DrawText(
            "SHIFT: Down",
            20,
            70,
            20,
            BLACK
        );

        DrawText(
            "Arrow: Camera",
            20,
            95,
            20,
            BLACK
        );

        DrawText(
            "B: Reset",
            20,
            120,
            20,
            BLACK
        );


        EndDrawing();
    }


    CloseWindow();

    return 0;
}