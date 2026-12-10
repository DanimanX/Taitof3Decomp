/* ROM 0x047C6C: bring the right wing to its resting position and draw it. */
#include "gl_auto.h"
#include <stdbool.h>


static void settle_wing(const f3mem_t *m, uint32_t obj)
{
    /* 0x047C6C addi.l; 0x047C74 cmpi.l; 0x047C7C branch */
    uint32_t x = rd32(m, obj + 0xE4u) - 0xC0u;
    wr32(m, obj + 0xE4u, x);
    if ((int32_t)x > 0x2800)
        return;

    /* 0x047C80 clamp; 0x047C88 select drawing state; 0x047C90 set phase */
    wr32(m, obj + 0xE4u, 0x2800u);
    wr32(m, obj + 0xC4u, 0x047C96u);
    wr16(m, obj + 0xC0u, 2u);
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

/* ROM 0x047C96: derive the wing position, check for hits, and queue the sprite. */
static int draw_wing(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x047C96 through 0x047CA8: combine the parent coordinates and wing offsets. */
    for (unsigned i = 0; i < 3u; ++i) {
        r->d[i] = rd32(m, obj + 8u + 4u * i) + rd32(m, obj + 0xE4u + 4u * i);
        wr32(m, obj + 0xCCu + 4u * i, r->d[i]);
    }

    /* 0x047CAE through 0x047CC2: skip hit tests in the detached or inactive state. */
    uint32_t detached = rd32(m, obj + 0xD4u);
    bool broken = (int16_t)rd16(m, obj + 0xC2u) < 0;
    if (detached == 0u && (int16_t)rd16(m, obj + 0x36u) >= 0) {
        /* 0x047CC4 / 0x047D00: hit box dimensions depend on wing health. */
        uint32_t x = r->d[0], y = r->d[1];
        r->d[2] = x - 0x1000u;
        r->d[3] = x + 0x1000u;
        r->d[4] = y - (broken ? 0x800u : 0x2000u);
        r->d[5] = y + 0x2000u;
        /* 0x047CE8 / 0x047D24 jsr */
        push_long(m, r, broken ? 0x047D2Au : 0x047CEEu);
        if (check_hits(m, r) != 0)
            return -1;

        /* 0x047CEE / 0x047D2A: extract damage and update the target health word. */
        uint16_t hit = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u) {
            hit &= 0x3FFFu;
            r->d[0] = set_word(r->d[0], hit);
            uint32_t health = obj + (broken ? 0x36u : 0xC2u);
            uint16_t remaining = (uint16_t)(rd16(m, health) - hit);
            wr16(m, health, remaining);
            if ((int16_t)remaining < 0) {
                /* 0x047DA4 (no capture reaches it yet, not counted): wing destruction. */
                if (!broken)
                    return -1;
                /* 0x047D38 move.w #0,$36(a4) */
                wr16(m, health, 0u);
            }
            /* 0x047D3E through 0x047D50: start the hit flashes. */
            if (broken && (int16_t)rd16(m, obj + 0x3Au) < 0)
                wr16(m, obj + 0x3Au, 1u);
            if ((int16_t)rd16(m, obj + 0xC8u) < 0)
                wr16(m, obj + 0xC8u, 1u);
        }
    }

    /* 0x047D56 through 0x047D86: select graphic variant and flash palette. */
    r->d[3] = detached != 0u ? 0x30u : 0x2Au;
    r->a[0] = 0x0C13E6u;
    broken = (int16_t)rd16(m, obj + 0xC2u) < 0;
    r->d[5] = broken ? 1u : 0u;
    if (broken) {
        if (rd16(m, obj + 0x3Au) == 0u)
            r->d[3] = 2u;
    } else {
        uint16_t flash = rd16(m, obj + 0xC8u);
        if ((int16_t)flash >= 0) {
            flash = (uint16_t)(flash - 1u);
            wr16(m, obj + 0xC8u, flash);
            if ((int16_t)flash >= 0)
                r->d[3] = 2u;
        }
    }

    /* 0x047D88 through 0x047D9E: apply the sprite origin and tail-call the renderer. */
    r->d[0] = rd32(m, obj + 0xCCu) - 0x2000u;
    r->d[1] = rd32(m, obj + 0xD0u);
    r->d[2] = detached;
    return detached == 0u ? Gl_02DB44(m, r) : Gl_029BD8(m, r);
}

int Gl_047C6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    settle_wing(m, obj);
    return draw_wing(m, r);
}
