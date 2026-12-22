
#include <3ds.h>
#include <citro2d.h>
#include <math.h>

#define PI 3.14159265f
#define FLOWER_COUNT 3
#define CYCLE_TIME 6.0f
#define SWAY_AMOUNT 3.0f
#define BEND_AMOUNT 1.5f

// Graphics resources
static C2D_SpriteSheet sheet;
static C2D_Sprite sprites[4];
static C3D_RenderTarget *top;

// Independent flower timing
static const float phases[FLOWER_COUNT] = {
    0.0f,
    2.0943951f,
    4.1887902f
};

// Update flower positions
static void updateFlower(int index, float time)
{
    float phase = time * (2.0f * PI / CYCLE_TIME)
                + phases[index];

    float sway = sinf(phase);

    C2D_SpriteSetPos(
        &sprites[index + 1],
        SWAY_AMOUNT * sway,
        BEND_AMOUNT * fabsf(sway)
    );
}

// Render the top screen
static void drawScene(float time)
{
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    C2D_TargetClear(top, C2D_Color32(255, 255, 255, 255));
    C2D_SceneBegin(top);

    // Static meadow
    C2D_DrawSprite(&sprites[0]);

    // Animated flower layers
    for (int i = 0; i < FLOWER_COUNT; i++)
    {
        updateFlower(i, time);
        C2D_DrawSprite(&sprites[i + 1]);
    }

    C3D_FrameEnd(0);
}

int main(void)
{
    gfxInitDefault();

    if (!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE))
        goto exit_gfx;

    if (!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))
        goto exit_c3d;

    C2D_Prepare();

    if (R_FAILED(romfsInit()))
        goto exit_c2d;

    top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    if (!top)
        goto exit_romfs;

    sheet = C2D_SpriteSheetLoad(
        "romfs:/gfx/Miissenger.t3x"
    );

    if (!sheet || C2D_SpriteSheetCount(sheet) != 4)
        goto exit_romfs;

    for (int i = 0; i < 4; i++)
        C2D_SpriteFromSheet(&sprites[i], sheet, i);

    // Main application loop
    u64 startTime = osGetTime();

    while (aptMainLoop())
    {
        hidScanInput();

        if (hidKeysDown() & KEY_START)
            break;

        float time = (float)(osGetTime() - startTime) / 1000.0f;

        drawScene(time);
    }

exit_romfs:
    if (sheet)
        C2D_SpriteSheetFree(sheet);

    romfsExit();

exit_c2d:
    C2D_Fini();

exit_c3d:
    C3D_Fini();

exit_gfx:
    gfxExit();
    return 0;
}
