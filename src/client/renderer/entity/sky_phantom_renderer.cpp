
#include "client/renderer/entity/sky_phantom_renderer.h"
#include "platform/dcache.h"
#include "client/renderer/entity/mob_model.h"
#include "world/entity/monster/sky_phantom.h"
#include "gpu/texture.h"
#include <math.h>

static const float PI = 3.14159265f, DEG2RAD = PI / 180.0f;

enum { P_HEAD, P_BEAK, P_HORN0, P_HORN1, P_BODY, P_WING0, P_WING1, P_TAIL, P_TAIL2, P_COUNT };
static MobPart parts[P_COUNT];
static bool    g_built = false;
static Texture g_tex;
static bool    g_have = false;

static void build() {
    if (g_built) return;
    g_built = true;

    mobBuildBox(parts[P_HEAD].base,  -6, -13, -5,  6, -4,  5,  0,  0, 10,  8,  8, false, 0.0f);
    mobBuildBox(parts[P_BEAK].base,  -2, -11, -9,  2, -8, -5, 16,  0,  4,  4,  3, false, 0.0f);
    mobBuildBox(parts[P_HORN0].base, -7, -17,  1, -4, -12,  8, 32,  0,  2,  3,  2, false, 0.0f);
    mobBuildBox(parts[P_HORN1].base,  4, -17,  1,  7, -12,  8, 32,  0,  2,  3,  2, true,  0.0f);
    mobBuildBox(parts[P_BODY].base,  -4,  -4, -5,  4,  7,  5,  0,  8,  6, 10,  8, false, 0.0f);
    mobBuildBox(parts[P_WING0].base, -46,  -1, -6, -3,  1,  6, 32,  8, 32,  4,  8, false, 0.0f);
    mobBuildBox(parts[P_WING1].base,   3,  -1, -6, 46,  1,  6, 32,  8, 32,  4,  8, true,  0.0f);
    mobBuildBox(parts[P_TAIL].base,   -1,   4,  2,  1, 12,  5,  0, 20,  2,  6,  3, false, 0.0f);
    mobBuildBox(parts[P_TAIL2].base,  -1,  12,  4,  1, 18,  7,  0, 20,  2,  6,  3, false, 0.0f);

    parts[P_HEAD].px = 0;   parts[P_HEAD].py = -8;  parts[P_HEAD].pz = 0;
    parts[P_BEAK].px = 0;   parts[P_BEAK].py = -8;  parts[P_BEAK].pz = -5;
    parts[P_HORN0].px = -5; parts[P_HORN0].py = -12; parts[P_HORN0].pz = 1;
    parts[P_HORN1].px =  5; parts[P_HORN1].py = -12; parts[P_HORN1].pz = 1;
    parts[P_BODY].px = 0;   parts[P_BODY].py = 1;   parts[P_BODY].pz = 0;
    parts[P_WING0].px = -3; parts[P_WING0].py = 0;  parts[P_WING0].pz = 0;
    parts[P_WING1].px =  3; parts[P_WING1].py = 0;  parts[P_WING1].pz = 0;
    parts[P_TAIL].px = 0;   parts[P_TAIL].py = 4;   parts[P_TAIL].pz = 3;
    parts[P_TAIL2].px = 0;  parts[P_TAIL2].py = 12; parts[P_TAIL2].pz = 5;

    parts[P_HEAD].head = true;

    dcacheFlush(parts, sizeof(parts));
}

SkyPhantomRenderer::SkyPhantomRenderer() { shadowRadius = 0.9f; shadowStrength = 1.0f; }

void SkyPhantomRenderer::render(Entity* e, float x, float y, float z, float rot, float a) {
    if (!g_have) {
        g_have = textureLoad16("data/images/mob/phantom.png", &g_tex, TEX_FMT_5551);
        if (!g_have) return;
    }
    build();
    SkyPhantom* mob = (SkyPhantom*)e;

    const MobAnim m = mobAnimSetup(mob, rot, a);
    const float age = mob->tickCount + a;

    const float flapAmp = mob->isSwooping() ? 0.9f : 0.55f;
    const float flap = sinf(age * (mob->isSwooping() ? 1.6f : 0.8f)) * flapAmp;
    parts[P_WING0].zRot =  flap;
    parts[P_WING1].zRot = -flap;

    const float sway = sinf(age * 0.11f);
    parts[P_TAIL].yRot  =  sway * 0.18f;
    parts[P_TAIL2].yRot =  sinf(age * 0.11f + 0.7f) * 0.3f;
    parts[P_TAIL2].xRot = -0.15f;

    const float pitch = m.pitch * 0.6f * DEG2RAD;
    for (int i = 0; i < P_COUNT; i++) {
        if (i == P_WING0 || i == P_WING1) parts[i].xRot = pitch * 0.5f;
        else if (i == P_TAIL2)           parts[i].xRot = pitch - 0.15f;
        else                              parts[i].xRot = pitch;
        parts[i].yRot = (i == P_TAIL || i == P_TAIL2) ? parts[i].yRot : 0.0f;
    }

    mobRenderParts(mob, parts, P_COUNT, &g_tex, x, y, z, m.bodyRot, a, 0xFFFFFFFFu,
                   8.0f, 4.0f, 1.0f);
}
