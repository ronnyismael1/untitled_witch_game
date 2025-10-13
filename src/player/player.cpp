#include "player.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
# include "raymath.h"
#pragma GCC diagnostic pop

static void
UpdateBody(Position* p, float rot, char side, char forward, bool jumpPressed, bool crouchHold)
{
    Vector2 input = (Vector2){ (float)side, (float)-forward };

#ifdef NORMALIZE_INPUT
    // Slow down diagonal movement
    if ((side != 0) && (forward != 0)) input = Vector2Normalize(input);
#endif

    float delta = GetFrameTime();

    if (!p->isGrounded)
    {
        p->velocity.y -= (GRAVITY * delta);
    }

    if (p->isGrounded && jumpPressed)
    {
        p->velocity.y = JUMP_FORCE;
        p->isGrounded = false;

        // Sound can be played at this moment
        //SetSoundPitch(fxJump, 1.0f + (GetRandomValue(-100, 100)*0.001));
        //PlaySound(fxJump);
    }

    Vector3 front = (Vector3){ sin(rot), 0.f, cos(rot) };
    Vector3 right = (Vector3){ cos(-rot), 0.f, sin(-rot) };

    Vector3 desiredDir = (Vector3){ input.x * right.x + input.y * front.x, 0.0f, input.x * right.z + input.y * front.z, };
    p->dir = Vector3Lerp(p->dir, desiredDir, CONTROL * delta);

    float decel = (p->isGrounded ? FRICTION : AIR_DRAG);
    Vector3 hvel = (Vector3){ p->velocity.x * decel, 0.0f, p->velocity.z * decel };

    float hvelLength = Vector3Length(hvel); // Magnitude
    if (hvelLength < (MAX_SPEED*0.01f))
    {
        hvel = (Vector3){ };
    }

    // This is what creates strafing
    float speed = Vector3DotProduct(hvel, p->dir);

    // Whenever the amount of acceleration to add is clamped by the maximum acceleration constant,
    // a Player can make the speed faster by bringing the direction closer to horizontal velocity angle
    // More info here: https://youtu.be/v3zT3Z5apaM?t=165
    float maxSpeed = (crouchHold ? CROUCH_SPEED : MAX_SPEED);
    float accel = Clamp(maxSpeed - speed, 0.f, MAX_ACCEL * delta);
    hvel.x += p->dir.x * accel;
    hvel.z += p->dir.z * accel;

    p->velocity.x = hvel.x;
    p->velocity.z = hvel.z;

    p->coords.x += p->velocity.x * delta;
    p->coords.y += p->velocity.y * delta;
    p->coords.z += p->velocity.z * delta;

    // Fancy collision system against the floor
    if (p->coords.y <= 0.0f)
    {
        p->coords.y = 0.0f;
        p->velocity.y = 0.0f;
        p->isGrounded = true; // Enable jumping
    }
}

void
player_init(PlayerSys* p)
{
    p->player.position.coords.x = 0.0f;
    p->player.position.coords.y = 0.0f;
    p->player.position.coords.z = 0.0f;
    p->headLerp = STAND_HEIGHT;
    p->lookRotation = (Vector2){ 0.0f, 0.0f };
    p->lean = (Vector2){ 0.0f, 0.0f };
    p->headTimer = 0.0f;
    p->walkLerp = 0.0f;
    p->sensitivity = { 0.001f, 0.001f };
    p->player.health = 100.0f;
    p->player.mana = 100.0f;
}

void
player_update(PlayerSys* p)
{
    Vector2 mouseDelta = GetMouseDelta();
    p->lookRotation.x -= mouseDelta.x * p->sensitivity.x;
    p->lookRotation.y += mouseDelta.y * p->sensitivity.y;

    char sideway = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
    char forward = (IsKeyDown(KEY_W) - IsKeyDown(KEY_S));
    bool crouching = IsKeyDown(KEY_LEFT_CONTROL);

    UpdateBody(&p->player.position, p->lookRotation.x, sideway, forward, IsKeyPressed(KEY_SPACE), crouching);

    float delta = GetFrameTime();
    p->headLerp = Lerp(p->headLerp, (crouching ? CROUCH_HEIGHT : STAND_HEIGHT), 20.0f * delta);
}

void
player_render(void)
{
    // Texture2D tex = assets_get(a, TEXTURE_PLAYER);
    // render_draw_tile(tex, 0, 0, p->player.position.coords.x, p->player.position.coords.y);
}
