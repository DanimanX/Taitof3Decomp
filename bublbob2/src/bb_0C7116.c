/* ROM 0x0C7116: spawn a moving effect near its parent and request sound 0x41. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t args = r->a[7] - 12u;

    wr32(m, args + 8u, r->a[5] - 0x60B8u);
    wr16(m, args + 6u, 0x40u);
    wr16(m, args + 4u, 0x2Bu);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, ret);
    h_0174B2(m, r);
    r->a[7] += 12u;
    return rd32(m, args);
}

static uint32_t parent_speed(const f3mem_t *m, uint32_t parent)
{
    int32_t index = (int16_t)rd16(m, parent + 0x4Cu);
    return rd32(m, 0x01BCE0u + (uint32_t)(index * 4));
}

int Bb_0C7116(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t parent = rd32(m, sp + 0x12u); /* 0x0C711A */

    uint32_t effect;

    push_movem(m, r, 0x4103u); /* 0x0C7116 */
    uint32_t saved = r->a[7];
    r->a[0] = parent; /* 0x0C711A */

    effect = allocate_effect(m, r, 0x0C7136u); /* 0x0C711E–0x0C7138 */
    r->a[6] = effect; /* 0x0C7136 */
    if (effect == 0u) { /* 0x0C713C–0x0C7142 */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C7144 */
        goto out; /* 0x0C714A */
    }

    wr8(m, effect, 0x8Cu); /* 0x0C714E */
    wr8(m, effect + 0x1u, 0x0u); /* 0x0C7152 */
    wr8(m, effect + 0x2u, 0x0u); /* 0x0C7158 */
    wr16(m, effect + 0x4u, 0x0u); /* 0x0C715E */
    wr16(m, effect + 0x10u, 0x0u); /* 0x0C7164 */
    wr16(m, effect + 0x12u, 0x0u); /* 0x0C716A */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C7170 */
    wr16(m, effect + 0x16u, 0x0u); /* 0x0C7176 */
    wr8(m, effect + 0xEu, 0x0u); /* 0x0C717C */
    wr32(m, effect + 0x38u, 0xC351Cu); /* 0x0C7182 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C718A */
    wr16(m, effect + 0x3Cu, 0x0u); /* 0x0C7190 */
    wr32(m, effect + 0x30u, parent); /* 0x0C7196 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C719A */
    wr8(m, effect + 0x14u, rd8(m, sp + 0x5u)); /* 0x0C71A0 */
    wr8(m, effect + 0x22u, 0x4u); /* 0x0C71A6 */
    push_long(m, r, effect); /* 0x0C71AC */
    push_long(m, r, 0x0C71B4u); /* 0x0C71AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C71B4 */

    uint32_t velocity = parent_speed(m, parent) + 0x18000u; /* 0x0C71B8–0x0C71C4 */
    uint32_t dx = 0x20000u; /* 0x0C71CA */
    if (rd8(m, parent + 3u) & 1u) { /* 0x0C71D0–0x0C71D6 */
        velocity = 0u - velocity; /* 0x0C71D8 */
        dx = 0u - dx; /* 0x0C71DA */
        wr8(m, effect, rd8(m, effect) | 2u); /* 0x0C71DC */
    }
    wr32(m, effect + 0x2Cu, velocity); /* 0x0C71E0 */
    dx += rd32(m, sp + 0xAu); /* 0x0C71E4 */
    r->d[0] = velocity;
    r->d[1] = dx;
    wr32(m, effect + 6u, dx); /* 0x0C71E8 */
    wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C71EC */
    uint32_t a5 = r->a[5];
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0C71F2–0x0C7204 */
        wr16(m, a5 - 0x32B4u, 0x41u); /* 0x0C7214 */
        push_word(m, r, 0x41u); /* 0x0C721A */
        push_long(m, r, 0x0C7224u); /* 0x0C721E */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u; /* 0x0C7224 */
    } else { /* 0x0C7206–0x0C7212: 0x41 never passes the 0x8B sound check. */
        push_word(m, r, 0x41u);
        r->a[7] += 2u;
    }
out:
    r->d[0] = rd32(m, saved + 0u); /* 0x0C7226 */
    r->d[1] = rd32(m, saved + 4u);
    r->a[0] = rd32(m, saved + 8u);
    r->a[6] = rd32(m, saved + 12u);
    r->a[7] = sp + 4u; /* 0x0C722A */
    return 0;
}
