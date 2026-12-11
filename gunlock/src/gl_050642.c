/* ROM 0x050642: midboss/boss multi-part controller (hitboxes, damage, sprites, pod emitters). */
#include "gl_auto.h"

static int run_047e32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t v, idx;
    uint32_t target;

    r->d[2] = r->d[2] + 0x00000100u;
    r->a[0] = rd32(m, a3 + 0x04u);
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));
    r->d[6] = set_word(r->d[6], rd16(m, a3));

    v = rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[6] * 2));
    r->d[6] = set_word(r->d[6], v);
    if ((int16_t)v < 0) {
        r->d[6] = 0u;
        wr16(m, a3, 0u);
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    idx = rd16(m, a3 + 0x02u);
    r->d[3] = set_word(r->d[3], idx);

    switch ((int16_t)idx) {
    case 0:
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 5));
        r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5] + 4u) & 0x00FFu) >> 3));
        break;
    case 1:
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 4));
        r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5] + 8u) & 0x00FFu) >> 4));
        break;
    case 2:
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
        r->d[6] = set_word(r->d[6], (uint16_t)(((uint16_t)r->d[6] << 3) - (uint16_t)r->d[3]));
        break;
    case 3: {
        uint16_t d6w = (uint16_t)r->d[6];
        uint16_t d3w;
        uint16_t d5w = (uint16_t)r->d[5];
        d3w = d6w;
        d6w = (uint16_t)((d6w << 3) - d3w);
        d3w = (uint16_t)((d5w >> 8) & 0x00F0u);
        r->d[5] = set_word(r->d[5], d5w & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        d5w = (uint16_t)(d3w - (d3w >> 3));
        r->d[5] = set_word(r->d[5], d5w);
        d3w = (uint16_t)(d3w >> 3);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[6] = set_word(r->d[6], (uint16_t)(d6w + d5w));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    }
    case 4: {
        uint32_t t = r->d[5];
        r->d[5] = r->d[6];
        r->d[6] = t;
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] * 2u));
        break;
    }
    default:
        return -1; /* 0x047E50 invalid table index (no capture reaches it yet, not counted) */
    }

    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 2));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] * 2u));
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[3]));

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = set_word(r->d[3], (uint16_t)(((uint16_t)r->d[3] & 0x00C0u) + 0x0012u));

    r->a[0] = rd32(m, a3 + 0x08u) + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6];
    target = rd32(m, a3 + 0x0Cu);
    r->a[3] = target;
    if (target == 0x00029BD8u)
        return Gl_029BD8(m, r);
    if (target == 0x0002A04Eu)
        return Gl_02A04E(m, r);
    return -1; /* 0x047ECA unimplemented target (no capture reaches it yet, not counted) */
}

static int step_turret_part(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                            uint32_t box_off, uint32_t flash_off, uint32_t hp_off,
                            uint32_t flash_d3, uint32_t spr_d0, uint16_t spr_d1_w,
                            uint32_t spr_tbl, uint16_t d2_w, uint16_t d3_w,
                            uint32_t dx, uint32_t dy,
                            uint32_t ret_307f8, uint32_t ret_2a254, uint32_t ret_30446)
{
    int16_t hp;

    r->a[0] = a4 + box_off;
    push_long(m, r, ret_307f8);
    if (Gl_0307F8(m, r) != 0)
        return -1;
    if ((uint16_t)r->d[1] == 0u) {
        wr8(m, a4 + flash_off, 0u);
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
        hp = (int16_t)(rd16(m, a4 + hp_off) - (uint16_t)r->d[0]);
        wr16(m, a4 + hp_off, (uint16_t)hp);
        if (hp < 0)
            return -1; /* 0x050642 death path (no capture reaches it yet, not counted) */
        wr8(m, a4 + flash_off, (uint8_t)~rd8(m, a4 + flash_off));
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + flash_off) != 0u)
        r->d[3] = flash_d3;
    r->d[0] = (spr_d0 <= 0x7Fu || spr_d0 >= 0xFFFFFF80u) ? spr_d0 : set_word(r->d[0], (uint16_t)spr_d0);
    r->d[1] = (spr_d1_w <= 0x7Fu) ? (uint32_t)spr_d1_w : set_word(r->d[1], spr_d1_w);
    r->a[0] = spr_tbl;
    push_long(m, r, ret_2a254);
    if (Gl_02A254(m, r) != 0)
        return -1;

    r->d[2] = rd32(m, a4 + hp_off);
    r->d[2] = set_word(r->d[2], d2_w);
    r->d[3] = set_word(r->d[3], d3_w);
    r->d[4] = 0u;
    r->d[5] = rd32(m, a4 + 8u) + dx;
    r->d[6] = rd32(m, a4 + 0xCu) + dy;
    r->d[7] = rd32(m, a4 + 0x10u);
    r->a[0] = a4 + box_off;
    push_long(m, r, ret_30446);
    if (Gl_030446(m, r) != 0)
        return -1;
    return 0;
}

static int step_pod_part(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                         uint32_t mask_off, uint8_t mask_bit,
                         uint32_t box_off, uint32_t flash_off, uint32_t hp_off,
                         uint32_t spr_d0, uint16_t spr_d1_w,
                         uint32_t frame_off, uint16_t frame_add,
                         uint32_t dx, uint32_t dy,
                         uint32_t ret_307f8, uint32_t ret_2a2d4, uint32_t ret_30446)
{
    int16_t hp;

    if ((rd8(m, a4 + mask_off) & mask_bit) != 0u)
        return -1; /* 0x0511C6 pod destroyed (no capture reaches it yet, not counted) */
    if ((int16_t)rd16(m, a4 + hp_off) < 0)
        return -1; /* 0x0511C6 pod negative HP (no capture reaches it yet, not counted) */

    r->a[0] = a4 + box_off;
    push_long(m, r, ret_307f8);
    if (Gl_0307F8(m, r) != 0)
        return -1;
    if ((uint16_t)r->d[1] == 0u) {
        wr8(m, a4 + flash_off, 0u);
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
        hp = (int16_t)(rd16(m, a4 + hp_off) - (uint16_t)r->d[0]);
        wr16(m, a4 + hp_off, (uint16_t)hp);
        if (hp < 0)
            return -1; /* 0x0511C6 pod death (no capture reaches it yet, not counted) */
        wr8(m, a4 + flash_off, (uint8_t)~rd8(m, a4 + flash_off));
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + flash_off) != 0u)
        r->d[3] = 0x5Au;
    r->d[0] = spr_d0;
    r->d[1] = set_word(r->d[1], spr_d1_w);
    r->d[5] = set_word(r->d[5], (uint16_t)((rd16(m, a4 + frame_off) >> 2) + frame_add));
    r->a[0] = 0x000C4992u;
    push_long(m, r, ret_2a2d4);
    if (Gl_02A2D4(m, r) != 0)
        return -1;

    r->d[2] = rd32(m, a4 + hp_off);
    r->d[2] = set_word(r->d[2], 1u);
    r->d[3] = set_word(r->d[3], 1u);
    r->d[4] = 3u;
    r->d[5] = rd32(m, a4 + 8u) + dx;
    r->d[6] = rd32(m, a4 + 0xCu) + dy;
    r->d[7] = rd32(m, a4 + 0x10u);
    r->a[0] = a4 + box_off;
    push_long(m, r, ret_30446);
    if (Gl_030446(m, r) != 0)
        return -1;
    return 0;
}

static int step_pod_bank(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                         uint32_t mask_off, uint32_t frame_off, uint16_t frame_add,
                         uint32_t pod_spr_d0, uint32_t dx,
                         uint32_t cap_flash_off, uint32_t cap_d0, uint32_t cap_d5,
                         uint32_t ret_cap_2a2d4,
                         const uint32_t boxes[4], const uint32_t flashes[4],
                         const uint32_t hps[4], const uint16_t spr_ys[4],
                         const uint32_t dys[4], const uint32_t rets[4][3])
{
    int i;

    for (i = 0; i < 4; i++) {
        if (step_pod_part(m, r, a4, mask_off, (uint8_t)(1u << i),
                          boxes[i], flashes[i], hps[i],
                          pod_spr_d0, spr_ys[i], frame_off, frame_add,
                          dx, dys[i], rets[i][0], rets[i][1], rets[i][2]) != 0)
            return -1;
    }

    if (rd8(m, a4 + mask_off) == 0x0Fu)
        return -1; /* 0x051564/051A36 all pods dead (no capture reaches it yet, not counted) */

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + cap_flash_off) != 0u)
        r->d[3] = 0x5Au;
    r->d[0] = cap_d0;
    r->d[1] = set_word(r->d[1], 0x00A0u);
    r->d[5] = cap_d5;
    r->a[0] = 0x000C4988u;
    push_long(m, r, ret_cap_2a2d4);
    if (Gl_02A2D4(m, r) != 0)
        return -1;
    return 0;
}

int Gl_050642(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t left_boxes[4] = { 0x210u, 0x220u, 0x230u, 0x240u };
    static const uint32_t left_flashes[4] = { 0x216u, 0x226u, 0x236u, 0x246u };
    static const uint32_t left_hps[4] = { 0x214u, 0x224u, 0x234u, 0x244u };
    static const uint32_t right_boxes[4] = { 0x250u, 0x260u, 0x270u, 0x280u };
    static const uint32_t right_flashes[4] = { 0x256u, 0x266u, 0x276u, 0x286u };
    static const uint32_t right_hps[4] = { 0x254u, 0x264u, 0x274u, 0x284u };
    static const uint16_t pod_ys[4] = { 0x88u, 0x98u, 0xA8u, 0xB8u };
    static const uint32_t pod_dys[4] = { 0x0000CC00u, 0x0000E400u, 0x0000FC00u, 0x00011400u };
    static const uint32_t left_rets[4][3] = {
        { 0x000511FAu, 0x00051236u, 0x0005125Eu },
        { 0x000512DAu, 0x00051316u, 0x0005133Eu },
        { 0x000513BCu, 0x000513F8u, 0x00051420u },
        { 0x0005149Eu, 0x000514DAu, 0x00051502u }
    };
    static const uint32_t right_rets[4][3] = {
        { 0x000516C4u, 0x00051702u, 0x0005172Au },
        { 0x000517A6u, 0x000517E4u, 0x0005180Cu },
        { 0x0005188Au, 0x000518C8u, 0x000518F0u },
        { 0x0005196Eu, 0x000519ACu, 0x000519D4u }
    };
    uint32_t a4 = r->a[4];
    uint16_t saved_d5;

    /* 050642 -> 050752 -> 050862 -> 050978 -> 050A8E -> 050BA4 */
    if (step_turret_part(m, r, a4, 0x108u, 0x106u, 0x104u, 0x42u,
                         0xFFFFFFC8u, 0x48u, 0x000C4946u, 5u, 5u,
                         0xFFFFAC00u, 0x00006C00u,
                         0x0005064Cu, 0x00050680u, 0x000506A8u) != 0)
        return -1;
    if (rd32(m, a4 + 0x110u) != 0x00050752u)
        return -1; /* 0x05074C alt branch (no capture reaches it yet, not counted) */

    if (step_turret_part(m, r, a4, 0x118u, 0x116u, 0x114u, 0x42u,
                         0x38u, 0x48u, 0x000C494Cu, 5u, 5u,
                         0x00005400u, 0x00006C00u,
                         0x0005075Cu, 0x00050790u, 0x000507B8u) != 0)
        return -1;
    if (rd32(m, a4 + 0x120u) != 0x00050862u)
        return -1; /* 0x05085C alt branch (no capture reaches it yet, not counted) */

    if (step_turret_part(m, r, a4, 0x128u, 0x126u, 0x124u, 0x42u,
                         0xFFFFFFE8u, 0x0190u, 0x000C4952u, 2u, 8u,
                         0xFFFFDC00u, 0x00025800u,
                         0x0005086Cu, 0x000508A2u, 0x000508CCu) != 0)
        return -1;
    if (rd32(m, a4 + 0x130u) != 0x00050978u)
        return -1; /* 0x050972 alt branch (no capture reaches it yet, not counted) */

    if (step_turret_part(m, r, a4, 0x138u, 0x136u, 0x134u, 0x42u,
                         0x18u, 0x0190u, 0x000C4958u, 2u, 8u,
                         0x00002A00u, 0x00025800u,
                         0x00050982u, 0x000509B8u, 0x000509E2u) != 0)
        return -1;
    if (rd32(m, a4 + 0x158u) != 0x00050A8Eu)
        return -1; /* 0x050A88 alt branch (no capture reaches it yet, not counted) */

    if (step_turret_part(m, r, a4, 0x144u, 0x15Eu, 0x15Cu, 0x42u,
                         0xFFFFFFE8u, 0x0150u, 0x000C495Eu, 2u, 2u,
                         0xFFFFDC00u, 0x0001F800u,
                         0x00050A98u, 0x00050ACEu, 0x00050AF8u) != 0)
        return -1;
    if (rd32(m, a4 + 0x178u) != 0x00050BA4u)
        return -1; /* 0x050B9E alt branch (no capture reaches it yet, not counted) */

    if (step_turret_part(m, r, a4, 0x164u, 0x17Eu, 0x17Cu, 0x42u,
                         0x18u, 0x0150u, 0x000C4964u, 2u, 2u,
                         0x00002400u, 0x0001F800u,
                         0x00050BAEu, 0x00050BE4u, 0x00050C0Eu) != 0)
        return -1;
    if (rd32(m, a4 + 0x180u) != 0x00050CBAu)
        return -1; /* 0x050CB4 alt branch (no capture reaches it yet, not counted) */

    /* 050CBA */
    if (rd8(m, a4 + 0x9Fu) != 0u && rd8(m, a4 + 0xBFu) != 0u)
        return -1; /* 0x050CBA active hitbox (no capture reaches it yet, not counted) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + 0x186u) != 0u)
        r->d[3] = 0x5Au;
    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], 0x0150u);
    r->a[0] = 0x000C496Au;
    push_long(m, r, 0x00050D06u);
    if (Gl_02A254(m, r) != 0)
        return -1;
    if (rd8(m, a4 + 0x9Fu) != 0u)
        return -1; /* 0x050D06 branch (no capture reaches it yet, not counted) */
    if (rd32(m, a4 + 0x190u) != 0x00050DE8u)
        return -1; /* 0x050DE2 alt branch (no capture reaches it yet, not counted) */

    /* 050DE8 */
    if (step_turret_part(m, r, a4, 0x198u, 0x196u, 0x194u, 0x5Au,
                         0u, 0x00E8u, 0x000C4970u, 5u, 5u,
                         0u, 0x00015C00u,
                         0x00050DF2u, 0x00050E28u, 0x00050E50u) != 0)
        return -1;
    if (rd32(m, a4 + 0x1A0u) != 0x00050EFCu)
        return -1; /* 0x050EF6 alt branch (no capture reaches it yet, not counted) */

    /* 050EFC */
    if (rd8(m, a4 + 0x197u) != 0u)
        return -1; /* 0x050EFC active hitbox (no capture reaches it yet, not counted) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + 0x1A6u) != 0u)
        r->d[3] = 0x5Au;
    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], 0x00E8u);
    r->a[0] = 0x000C497Cu;
    push_long(m, r, 0x00050F42u);
    if (Gl_02A254(m, r) != 0)
        return -1;
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], 0x00E8u);
    r->a[0] = 0x000C4976u;
    push_long(m, r, 0x00050F58u);
    if (Gl_02A254(m, r) != 0)
        return -1;
    if (rd8(m, a4 + 0x197u) != 0u)
        return -1; /* 0x050F58 branch (no capture reaches it yet, not counted) */
    if (rd32(m, a4 + 0x1B0u) != 0x00051098u)
        return -1; /* 0x051092 alt branch (no capture reaches it yet, not counted) */

    /* 051098 */
    if (rd8(m, a4 + 0xDFu) != 0u && rd8(m, a4 + 0xFFu) != 0u)
        return -1; /* 0x051098 active hitbox (no capture reaches it yet, not counted) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + 0x1B6u) != 0u)
        r->d[3] = 0x5Au;
    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], 0x0090u);
    r->a[0] = 0x000C4982u;
    push_long(m, r, 0x000510E4u);
    if (Gl_02A254(m, r) != 0)
        return -1;
    if (rd8(m, a4 + 0xDFu) != 0u)
        return -1; /* 0x0510E4 branch (no capture reaches it yet, not counted) */
    if (rd32(m, a4 + 0x1D8u) != 0x000511C6u)
        return -1; /* 0x0511C0 alt branch (no capture reaches it yet, not counted) */

    /* 0511C6 */
    if ((rd8(m, a4 + 0x62u) & 1u) != 0u)
        return -1; /* 0x0511C6 bit 0 (no capture reaches it yet, not counted) */
    if (step_pod_bank(m, r, a4, 0x1D5u, 0x1D6u, 0u,
                      0xFFFFFFD8u, 0xFFFFBE00u,
                      0x1DEu, 0xFFFFFFD0u, 0u, 0x000515AEu,
                      left_boxes, left_flashes, left_hps, pod_ys, pod_dys, left_rets) != 0)
        return -1;
    if (rd32(m, a4 + 0x1F8u) != 0x00051690u)
        return -1; /* 0x05168A alt branch (no capture reaches it yet, not counted) */

    /* 051690 */
    if ((rd8(m, a4 + 0x62u) & 2u) != 0u)
        return -1; /* 0x051690 bit 1 (no capture reaches it yet, not counted) */
    if (step_pod_bank(m, r, a4, 0x1F5u, 0x1F6u, 3u,
                      0x28u, 0x00004200u,
                      0x1FEu, 0x30u, 1u, 0x00051A80u,
                      right_boxes, right_flashes, right_hps, pod_ys, pod_dys, right_rets) != 0)
        return -1;
    if (rd32(m, a4 + 0x200u) != 0x00051B62u)
        return -1; /* 0x051B5C alt branch (no capture reaches it yet, not counted) */

    /* 051B62 */
    if (step_turret_part(m, r, a4, 0x208u, 0x206u, 0x204u, 0x42u,
                         0u, 0x20u, 0x000C49ACu, 5u, 5u,
                         0u, 0x00003000u,
                         0x00051B6Cu, 0x00051BA0u, 0x00051BC8u) != 0)
        return -1;

    if (rd8(m, a4 + 0x64u) != 0u)
        return -1; /* 0x051BC8 alt branch (no capture reaches it yet, not counted) */
    r->d[5] = ((int32_t)rd32(m, a4 + 0x1Cu) < 0) ? 1u : 0u;
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu) - 0x800u;
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 0x80u);
    r->d[4] = 0u;
    r->a[3] = a4 + 0x2D0u;
    push_long(m, r, 0x00051BF6u);
    if (run_047e32(m, r) != 0)
        return -1;

    if (rd8(m, a4 + 0x64u) != 0u)
        return -1; /* 0x051C98 alt branch (no capture reaches it yet, not counted) */
    r->d[5] = ((int32_t)rd32(m, a4 + 0x1Cu) < 0) ? 1u : 0u;
    push_word(m, r, (uint16_t)r->d[5]);
    r->d[0] = rd32(m, a4 + 8u) - 0x4000u;
    r->d[1] = rd32(m, a4 + 0xCu) + 0x2600u;
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 0x80u);
    r->d[4] = 0x40u;
    r->a[3] = a4 + 0x2E0u;
    push_long(m, r, 0x00051CCCu);
    if (run_047e32(m, r) != 0)
        return -1;

    saved_d5 = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[5] = set_word(r->d[5], saved_d5);
    r->d[0] = rd32(m, a4 + 8u) + 0x4000u;
    r->d[1] = rd32(m, a4 + 0xCu) + 0x2600u;
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 0x80u);
    r->d[4] = 0x40u;
    r->a[3] = a4 + 0x2F0u;
    push_long(m, r, 0x00051CF0u);
    if (run_047e32(m, r) != 0)
        return -1;

    if (rd32(m, a4 + 0x290u) != 0x00051CF6u)
        return -1; /* 0x051CF0 alt branch (no capture reaches it yet, not counted) */

    if (rd8(m, a4 + 0x63u) == 0u)
        return -1; /* 0x051CF6 active phase (no capture reaches it yet, not counted) */

    r->a[7] += 4u;
    return 0;
}
