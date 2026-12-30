
#include "client/renderer/entity/shulker_renderer.h"
#include "platform/dcache.h"
#include "client/renderer/entity/mob_model.h"
#include "world/entity/monster/shulker.h"
#include "gpu/texture.h"
#include <math.h>

static const float PI = 3.14159265f, DEG2RAD = PI / 180.0f;

enum { P_BODY, P_LID, P_COUNT };
static MobPart parts[P_COUNT];
static bool    g_built = false;
static Texture g_tex;
static bool    g_have = false;

static void build() {
    if (g_built) return;
    g_built = true;

    mobBuildBox(parts[P_BODY].base, -8, -8, -8,  8, 8,  8,  0, 0, 16, 16, 16, false, 0.0f);
    mobBuildBox(parts[P_LID].base,  -8, -16, -8,  8, -8,  8,  0, 16, 16, 8, 16, false, 0.0f);

    parts[P_BODY].px = 0;  parts[P_BODY].py = -8; parts[P_BODY].pz = 0;
    parts[P_LID].px = 0;   parts[P_LID].py = -8;  parts[P_LID].pz = 0;

    dcacheFlush(parts, sizeof(parts));
}

ShulkerRenderer::ShulkerRenderer() { shadowRadius = 0.5f; shadowStrength = 1.0f; }

void ShulkerRenderer::render(Entity* e, float x, float y, float z, float rot, float a) {
    if (!g_have) {
        g_have = textureLoad16("data/images/mob/shulker.png", &g_tex, TEX_FMT_5551);
        if (!g_have) return;
    }
    build();
    Shulker* mob = (Shulker*)e;

    const MobAnim m = mobAnimSetup(mob, rot, a);

    const float open = (float)mob->peek / 16.0f;
    parts[P_LID].xRot = -open * 0.55f;
    parts[P_LID].yRot = 0.0f;
    parts[P_BODY].xRot = parts[P_BODY].yRot = parts[P_BODY].zRot = 0.0f;

    mobRenderParts(mob, parts, P_COUNT, &g_tex, x, y, z, m.bodyRot, a, 0xFFFFFFFFu,
                   8.0f, 4.0f, 1.0f);
}
