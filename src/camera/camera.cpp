#include "camera.h"
#include "types.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
# include "raymath.h"
#pragma GCC diagnostic pop

static void
UpdateCameraFPS(Camera* c, PlayerSys* p)
{
    const Vector3 up = (Vector3){ 0.0f, 1.0f, 0.0f };
    const Vector3 targetOffset = (Vector3){ 0.0f, 0.0f, -1.0f };

    // Left and right
    Vector3 yaw = Vector3RotateByAxisAngle(targetOffset, up, p->lookRotation.x);

    // Clamp view up
    float maxAngleUp = Vector3Angle(up, yaw);
    maxAngleUp -= 0.001f; // Avoid numerical errors
    if ( -(p->lookRotation.y) > maxAngleUp) { p->lookRotation.y = -maxAngleUp; }

    // Clamp view down
    float maxAngleDown = Vector3Angle(Vector3Negate(up), yaw);
    maxAngleDown *= -1.0f; // Downwards angle is negative
    maxAngleDown += 0.001f; // Avoid numerical errors
    if ( -(p->lookRotation.y) < maxAngleDown) { p->lookRotation.y = -maxAngleDown; }

    // Up and down
    Vector3 right = Vector3Normalize(Vector3CrossProduct(yaw, up));

    // Rotate view vector around right axis
    float pitchAngle = -p->lookRotation.y - p->lean.y;
    pitchAngle = Clamp(pitchAngle, -PI/2 + 0.0001f, PI/2 - 0.0001f); // Clamp angle so it doesn't go past straight up or straight down
    Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);

    // Head animation
    // Rotate up direction around forward axis
    float headSin = sin(p->headTimer*PI);
    float headCos = cos(p->headTimer*PI);
    const float stepRotation = 0.01f;
    c->up = Vector3RotateByAxisAngle(up, pitch, headSin*stepRotation + p->lean.x);

    // Camera BOB
    const float bobSide = 0.1f;
    const float bobUp = 0.15f;
    Vector3 bobbing = Vector3Scale(right, headSin*bobSide);
    bobbing.y = fabsf(headCos*bobUp);

    c->position = Vector3Add(c->position, Vector3Scale(bobbing, p->walkLerp));
    c->target = Vector3Add(c->position, pitch);
}

void
camera_init(CameraSys* c, PlayerSys* p)
{
    c->headTimer = 0.0f;
    c->cam = {};
    c->cam.fovy = 60.0f;
    c->cam.projection = CAMERA_PERSPECTIVE;
    c->cam.position = (Vector3)
    {
        p->player.position.coords.x,
        p->player.position.coords.y + (BOTTOM_HEIGHT + p->headLerp),
        p->player.position.coords.z,
    };

    UpdateCameraFPS(&c->cam, p);
}

void
camera_update(CameraSys* c, PlayerSys* p)
{
    if (IsWindowResized())
    {
        // need new logic for 3d camera now
    }

    c->cam.position = (Vector3){
        p->player.position.coords.x,
        p->player.position.coords.y + (BOTTOM_HEIGHT + p->headLerp),
        p->player.position.coords.z,
    };

    float delta = GetFrameTime();
    char sideway = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
    char forward = (IsKeyDown(KEY_W) - IsKeyDown(KEY_S));

    if (p->player.position.isGrounded && ((forward != 0) || (sideway != 0)))
    {
        c->headTimer += delta * 3.0f;
        p->walkLerp = Lerp(p->walkLerp, 1.0f, 10.0f * delta);
        c->cam.fovy = Lerp(c->cam.fovy, 55.0f, 5.0f * delta);
    }
    else
    {
        p->walkLerp = Lerp(p->walkLerp, 0.0f, 10.0f * delta);
        c->cam.fovy = Lerp(c->cam.fovy, 60.0f, 5.0f * delta);
    }

    p->lean.x = Lerp(p->lean.x, sideway * 0.02f, 10.0f * delta);
    p->lean.y = Lerp(p->lean.y, forward * 0.015f, 10.0f * delta);

    UpdateCameraFPS(&c->cam, p);
}

