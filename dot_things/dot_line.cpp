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


class Line
{
public:
    Vector3 start_p = { -3.0f, 1.0f, 0.0f };
    Vector3 end_p = {  3.0f, 3.0f, 1.0f };

    void draw()
    {
        DrawLine3D(
            start_p,
            end_p,
            BLACK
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

    void cheakline(float sx, float sy, float sz, float ex, float ey, float ez){
        Vector3 SE = {(ex - sx), (ey - sy), (ez - sz)};
        Vector3 SM = {(position.x - sx), (position.y - sy), (position.z - sz)};
        
        float cp1 = ((SE.y * SM.z) - (SE.z * SM.y));
        float cp2 = ((SE.z * SM.x) - (SE.x * SM.z));
        float cp3 = ((SE.x * SM.y) - (SE.y * SM.x));

        float ip1 = SE.x * SM.x;
        float ip2 = SE.y * SM.y;
        float ip3 = SE.z * SM.z;
        float IP = ip1 + ip2 + ip3;

        float d_se_2 = ((SE.x) * (SE.x) + (SE.y) * (SE.y) + (SE.z) * (SE.z));
        
        float d_sm_2 = ((SM.x) * (SM.x) + (SM.y) * (SM.y) + (SM.z) * (SM.z));

        float epsilon = 0.001f;

        if (fabsf(cp1) < epsilon && fabsf(cp2) < epsilon && fabsf(cp3) < epsilon){
            if ((IP >= 0) && (d_se_2 >= d_sm_2)){
                cout << "線分と接触しました!" << endl;
            }
        }
        
    }

    void FollowLine(Line& line, float deltaTime)
    {
        static float t = 0.0f;

        t += deltaTime * 0.3f;

        if (t > 1.0f)
        {
            t = 0.0f;
        }

        position.x =
            line.start_p.x +
            (line.end_p.x - line.start_p.x) * t;

        position.y =
            line.start_p.y +
            (line.end_p.y - line.start_p.y) * t;

        position.z =
            line.start_p.z +
            (line.end_p.z - line.start_p.z) * t;
    }


    void Update(CameraController& camera, Line& line, float deltaTime)
    {
        if (IsKeyDown(KEY_LEFT_CONTROL) ||
            IsKeyDown(KEY_RIGHT_CONTROL))
        {
            FollowLine(line, deltaTime);
            return;
        }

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

    Line line;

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
            line,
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


        // 自分の点
        player.Draw();

        player.cheakline(line.start_p.x, line.start_p.y, line.start_p.z, 
                            line.end_p.x, line.end_p.y, line.end_p.z);
        line.draw();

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