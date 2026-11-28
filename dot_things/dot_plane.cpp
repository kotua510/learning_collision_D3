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


class Plane;

class PlayerPoint : public Point
{
public:

    // 平面をなぞるときに使う目標地点
    Vector3 plane_target = { 0.0f, 0.0f, 0.0f };
    bool tracing_plane = false;
    Vector3 trace_move = { 0.0f, 0.0f, 0.0f };

    PlayerPoint(float x, float y, float z)
        : Point(x, y, z)
    {
    }

    // Planeクラスを使って平面上を自動で移動する
    void TracePlane(Plane& plane, float speed, float deltaTime);

    void CheckPlane(Vector3 exam_position, float theta_x, float theta_y, float theta_z, string stan){
            Vector3 dis = {
        position.x - exam_position.x,
        position.y - exam_position.y,
        position.z - exam_position.z
    };

    Vector3 n;

    if (stan == "xy"){
        n = {0,0,1}; // xy方向
    }else if (stan == "yz"){
        n = {1,0,0}; // yz方向
    }else if (stan == "zx"){
        n = {0,1,0}; // xz方向
    }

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

    Vector3 nn = {
        n.x * R[0][0] + n.y * R[0][1] + n.z * R[0][2],
        n.x * R[1][0] + n.y * R[1][1] + n.z * R[1][2],
        n.x * R[2][0] + n.y * R[2][1] + n.z * R[2][2]
    };

    Vector3 v_ans = {
        nn.x * (position.x - exam_position.x),
        nn.y * (position.y - exam_position.y),
        nn.z * (position.z - exam_position.z)
    };

    float ans = v_ans.x + v_ans.y + v_ans.z;
    float epsilon = 0.001f;

    if (fabsf(ans) <= epsilon){
        cout << "平面と衝突しました!" << endl;
    }
    }


    void Update(CameraController& camera, float deltaTime)
    {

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


        // WASDの手動移動 + Vキーの自動トレース移動を合成
        position.x +=
            move.x * 5.0f * deltaTime + trace_move.x;

        position.y +=
            move.y * 5.0f * deltaTime + trace_move.y;

        position.z +=
            move.z * 5.0f * deltaTime + trace_move.z;

        // 1フレーム分の自動移動を消す
        trace_move = { 0.0f, 0.0f, 0.0f };
    }
};

class Plane
{
public:
    // 平面の中心位置
    Vector3 position = { 0.0f, 0.0f, 0.0f };

    // 平面の幅・奥行き
    float width = 10.0f;
    float depth = 10.0f;

    float stan;

    // XYZ方向の回転角度
    float theta_x = 0.0f;
    float theta_y = 0.0f;
    float theta_z = 0.0f;

    Plane(Vector3 position, float width, float depth)
    {
        this->position = position;
        this->width = width;
        this->depth = depth;
    }

    void Draw(Color color)
    {
        // 度 → ラジアン
        float rx = theta_x * DEG2RAD;
        float ry = theta_y * DEG2RAD;
        float rz = theta_z * DEG2RAD;

        // 各角度のsin, cos
        float cx = cosf(rx);
        float sx = sinf(rx);

        float cy = cosf(ry);
        float sy = sinf(ry);

        float cz = cosf(rz);
        float sz = sinf(rz);

        // 回転行列 R = Rz * Ry * Rx
        float R[3][3] = {
            {cz * cy,  cz * sy * sx - sz * cx,  cz * sy * cx + sz * sx},
            {sz * cy,  sz * sy * sx + cz * cx,  sz * sy * cx - cz * sx},
            {-sy,      cy * sx,                 cy * cx}
        };

        // XZ平面上の4頂点
        Vector3 p1 = {
            -width / 2.0f,
             0.0f,
            -depth / 2.0f
        };

        Vector3 p2 = {
             width / 2.0f,
             0.0f,
            -depth / 2.0f
        };

        Vector3 p3 = {
             width / 2.0f,
             0.0f,
             depth / 2.0f
        };

        Vector3 p4 = {
            -width / 2.0f,
             0.0f,
             depth / 2.0f
        };

        // 4頂点を回転させる
        auto RotatePoint = [&](Vector3 p)
        {
            return Vector3{
                R[0][0] * p.x + R[0][1] * p.y + R[0][2] * p.z,
                R[1][0] * p.x + R[1][1] * p.y + R[1][2] * p.z,
                R[2][0] * p.x + R[2][1] * p.y + R[2][2] * p.z
            };
        };

        p1 = RotatePoint(p1);
        p2 = RotatePoint(p2);
        p3 = RotatePoint(p3);
        p4 = RotatePoint(p4);

        // 中心位置を加える
        p1.x += position.x;
        p1.y += position.y;
        p1.z += position.z;

        p2.x += position.x;
        p2.y += position.y;
        p2.z += position.z;

        p3.x += position.x;
        p3.y += position.y;
        p3.z += position.z;

        p4.x += position.x;
        p4.y += position.y;
        p4.z += position.z;

        // 平面を2枚の三角形として描画
        DrawTriangle3D(p1, p2, p3, color);
        DrawTriangle3D(p1, p3, p4, color);

        // 枠線
        DrawLine3D(p1, p2, BLACK);
        DrawLine3D(p2, p3, BLACK);
        DrawLine3D(p3, p4, BLACK);
        DrawLine3D(p4, p1, BLACK);
    }
};

// PlayerPointを平面上で自動的になぞらせる
void PlayerPoint::TracePlane(Plane& plane, float speed, float deltaTime)
{
    // Vキーを押していないフレームでも、前回の移動が残らないようにする
    trace_move = { 0.0f, 0.0f, 0.0f };

    // 初回だけランダムな目標地点を決める
    if (!tracing_plane)
    {
        plane_target = {
            ((float)GetRandomValue(-1000, 1000) / 1000.0f) * plane.width / 2.0f,
            0.0f,
            ((float)GetRandomValue(-1000, 1000) / 1000.0f) * plane.depth / 2.0f
        };

        tracing_plane = true;
    }

    // 平面の回転行列を作る
    float rx = plane.theta_x * DEG2RAD;
    float ry = plane.theta_y * DEG2RAD;
    float rz = plane.theta_z * DEG2RAD;

    float cx = cosf(rx);
    float sx = sinf(rx);
    float cy = cosf(ry);
    float sy = sinf(ry);
    float cz = cosf(rz);
    float sz = sinf(rz);

    // R = Rz * Ry * Rx
    float R[3][3] = {
        {cz * cy,  cz * sy * sx - sz * cx,  cz * sy * cx + sz * sx},
        {sz * cy,  sz * sy * sx + cz * cx,  sz * sy * cx - cz * sx},
        {-sy,      cy * sx,                 cy * cx}
    };

    // 平面の中心から現在位置までのベクトル
    Vector3 dis = {
        position.x - plane.position.x,
        position.y - plane.position.y,
        position.z - plane.position.z
    };

    // ワールド座標 → 平面のローカル座標
    Vector3 local = {
        R[0][0] * dis.x + R[1][0] * dis.y + R[2][0] * dis.z,
        0.0f,
        R[0][2] * dis.x + R[1][2] * dis.y + R[2][2] * dis.z
    };

    // 目標地点までの方向
    Vector3 direction = {
        plane_target.x - local.x,
        0.0f,
        plane_target.z - local.z
    };

    float length = sqrtf(
        direction.x * direction.x +
        direction.z * direction.z
    );

    // 目標地点に到着したら、新しい目標地点を決める
    if (length < 0.05f)
    {
        plane_target = {
            ((float)GetRandomValue(-1000, 1000) / 1000.0f) * plane.width / 2.0f,
            0.0f,
            ((float)GetRandomValue(-1000, 1000) / 1000.0f) * plane.depth / 2.0f
        };

        return;
    }

    // 移動方向を正規化
    direction.x /= length;
    direction.z /= length;

    // 平面のローカル座標上で移動
    local.x += direction.x * speed * deltaTime;
    local.z += direction.z * speed * deltaTime;

    // 平面上なのでローカルYは常に0
    local.y = 0.0f;

    // 移動後の平面上の位置をワールド座標へ変換
    Vector3 traced_position = {
        plane.position.x +
            R[0][0] * local.x +
            R[0][2] * local.z,

        plane.position.y +
            R[1][0] * local.x +
            R[1][2] * local.z,

        plane.position.z +
            R[2][0] * local.x +
            R[2][2] * local.z
    };

    // ここではpositionを直接変更せず、
    // Update()でWASDの移動と合成する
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


    // 平面1をなぞる点
    PlayerPoint player(
        -6.0f,
        4.0f,
        -3.0f
    );

    // 平面2をなぞる点
    PlayerPoint player2(
        7.0f,
        5.0f,
        4.0f
    );


    // 傾いた平面1
    Plane plane1(
        { -6.0f, 4.0f, -3.0f },
        5.0f,
        5.0f
    );

    plane1.theta_x = 25.0f;
    plane1.theta_y = 15.0f;
    plane1.theta_z = 10.0f;

    // 傾いた平面2
    Plane plane2(
        { 7.0f, 5.0f, 4.0f },
        5.0f,
        5.0f
    );

    plane2.theta_x = -20.0f;
    plane2.theta_y = 25.0f;
    plane2.theta_z = 15.0f;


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


        // Vキーを押している間だけ自動トレース移動を作る
        // WASDの移動はこのあとUpdate()で常に処理する
        if (IsKeyDown(KEY_V))
        {
            player.TracePlane(plane1, 2.0f, deltaTime);
            player2.TracePlane(plane2, 2.0f, deltaTime);
        }

        // WASDの手動移動 + Vの自動トレース移動を実際に反映
        player.Update(camera, deltaTime);
        player2.Update(camera,deltaTime);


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


        // 傾いた平面
        plane1.Draw(RED);
        plane2.Draw(BLUE);


        // 自動で平面をなぞる点
        player.Draw();
        player2.Draw();

        // 平面との接触判定
        player.CheckPlane(
            plane1.position,
            plane1.theta_x,
            plane1.theta_y,
            plane1.theta_z,
            "zx"
        );

        player2.CheckPlane(
            plane2.position,
            plane2.theta_x,
            plane2.theta_y,
            plane2.theta_z,
            "zx"
        );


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
            "V : Trace tilted planes (WASD can be used at the same time)",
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

        DrawText(
            TextFormat(
                "Player2 Position: X %.2f  Y %.2f  Z %.2f",
                player2.position.x,
                player2.position.y,
                player2.position.z
            ),
            20,
            130,
            20,
            BLACK
        );


        EndDrawing();
    }


    CloseWindow();

    return 0;
}