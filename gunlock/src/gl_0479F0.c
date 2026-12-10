/* ROM 0x0479F0: move the left wing toward its outer limit and draw it. */
#include "gl_auto.h"
#include <stdbool.h>

/* ROM 0x047A46: move the wing inward and stop at its resting offset. */
static void settle_wing(const f3mem_t *m, uint32_t obj)
{
    /* 0x047A46 addi.l; 0x047A4E cmpi.l; 0x047A56 branch */
    uint32_t x = rd32(m, obj + 0xB4u) + 0xC0u;
    wr32(m, obj + 0xB4u, x);
    if ((int32_t)x < -0x2800)
        return;

    /* 0x047A5A clamp; 0x047A62 select drawing state; 0x047A6A set phase */
    wr32(m, obj + 0xB4u, 0xFFFFD800u);
    wr32(m, obj + 0x94u, 0x047A70u);
    wr16(m, obj + 0x90u, 2u);
}

/* ROM 0x025676: test the wing's collision box and process the hit result. */
static int check_hits(const f3mem_t *m, f3regs_t *r)
{
    /* 0x025676 jsr; 0x02567A bra.w */
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) != 0)
        return -1;
    return Gl_025930(m, r);
}

/* ROM 0x047A70: derive the wing position, check for hits, and queue the sprite. */
static int draw_wing(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x047A70 through 0x047A82: combine the parent coordinates and wing offsets. */
    for (unsigned i = 0; i < 3u; ++i) {
        r->d[i] = rd32(m, obj + 8u + 4u * i) + rd32(m, obj + 0xB4u + 4u * i);
        wr32(m, obj + 0x9Cu + 4u * i, r->d[i]);
    }

    /* 0x047A88 through 0x047A9C: skip hit tests in the detached or inactive state. */
    uint32_t detached = rd32(m, obj + 0xA4u);
    bool broken = (int16_t)rd16(m, obj + 0x92u) < 0;
    if (detached == 0u && (int16_t)rd16(m, obj + 0x36u) >= 0) {
        /* 0x047A9E / 0x047ADA: hit box dimensions depend on wing health. */
        uint32_t x = r->d[0], y = r->d[1];
        r->d[2] = x - 0x1000u;
        r->d[3] = x + 0x1000u;
        r->d[4] = y - (broken ? 0x800u : 0x2000u);
        r->d[5] = y + 0x2000u;
        /* 0x047AC2 / 0x047AFE jsr */
        push_long(m, r, broken ? 0x047B04u : 0x047AC8u);
        if (check_hits(m, r) != 0)
            return -1;

        /* 0x047AC8 / 0x047B04: extract damage and update the target health word. */
        uint16_t hit = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u) {
            hit &= 0x3FFFu;
            r->d[0] = set_word(r->d[0], hit);
            uint32_t health = obj + (broken ? 0x36u : 0x92u);
            uint16_t remaining = (uint16_t)(rd16(m, health) - hit);
            wr16(m, health, remaining);
            if ((int16_t)remaining < 0) {
                /* 0x047B7E (no capture reaches it yet, not counted): wing destruction. */
                if (!broken)
                    return -1;
                /* 0x047B12 move.w #0,$36(a4) */
                wr16(m, health, 0u);
            }
            /* 0x047B18 through 0x047B2A: start the hit flashes. */
            if (broken && (int16_t)rd16(m, obj + 0x3Au) < 0)
                wr16(m, obj + 0x3Au, 1u);
            if ((int16_t)rd16(m, obj + 0x98u) < 0)
                wr16(m, obj + 0x98u, 1u);
        }
    }

    /* 0x047B30 through 0x047B60: select graphic variant and flash palette. */
    r->d[3] = detached != 0u ? 0x30u : 0x2Au;
    r->a[0] = 0x0C13DAu;
    broken = (int16_t)rd16(m, obj + 0x92u) < 0;
    r->d[5] = broken ? 1u : 0u;
    if (broken) {
        if (rd16(m, obj + 0x3Au) == 0u)
            r->d[3] = 2u;
    } else {
        uint16_t flash = rd16(m, obj + 0x98u);
        if ((int16_t)flash >= 0) {
            flash = (uint16_t)(flash - 1u);
            wr16(m, obj + 0x98u, flash);
            if ((int16_t)flash >= 0)
                r->d[3] = 2u;
        }
    }

    /* 0x047B62 through 0x047B78: apply the sprite origin and tail-call the renderer. */
    r->d[0] = rd32(m, obj + 0x9Cu) + 0x2000u;
    r->d[1] = rd32(m, obj + 0xA0u);
    r->d[2] = detached;
    return detached == 0u ? Gl_02DB44(m, r) : Gl_029BD8(m, r);
}

int Gl_0479F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x0479F0 through 0x047A04: ease the horizontal speed and update the offset. */
    uint32_t speed = rd32(m, obj + 0xA8u);
    speed += (uint32_t)((int32_t)(0xFFFFFE80u - speed) >> 5);
    wr32(m, obj + 0xA8u, speed);
    r->d[0] = speed;
    uint32_t x = rd32(m, obj + 0xB4u) + speed;
    wr32(m, obj + 0xB4u, x);

    /* 0x047A08 cmpi.l; 0x047A10 branch; 0x047A3E set the settling state. */
    if ((int32_t)x < -0x2B00) {
        wr32(m, obj + 0x94u, 0x047A46u);
        settle_wing(m, obj);
    } else {
        /* 0x047A12 through 0x047A3A: ease the depth offset down to zero. */
        uint32_t depth = rd32(m, obj + 0xBCu);
        if (depth != 0u) {
            speed = rd32(m, obj + 0xB0u);
            speed += (uint32_t)((int32_t)(0xC0u - speed) >> 5);
            wr32(m, obj + 0xB0u, speed);
            r->d[0] = speed;
            depth -= speed;
            wr32(m, obj + 0xBCu, (int32_t)depth < 0 ? 0u : depth);
        }
    }
    return draw_wing(m, r);
}
