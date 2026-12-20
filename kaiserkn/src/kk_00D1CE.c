/* ROM 0x00D1CE: fighter knock-up/KO bounce task: set velocities, run the animation until landing, then dispatch via 0x00CD80. */
#include "kk_auto.h"

/* Reuse the static yielding animation / sound / dispatch helpers of kk_00CF62.c. */
#define Kk_00CF62 sKk_00D1CE_unused_00CF62
static int sKk_00D1CE_unused_00CF62(const f3mem_t *m, f3regs_t *r);
#include "kk_00CF62.c"
#undef Kk_00CF62

int Kk_00D1CE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const uint32_t a5 = r->a[5];
    int animation;

    switch (r->pc) {
    case 0x00D1CEu: goto L_D1CE;
    case 0x00D216u: goto L_D216;
    case 0x00690Au: goto L_690A;
    default: return -1;
    }

L_D1CE:
    if (rd16(m, a2 + 0x56u) == 9u &&                                  /* 0x00D1CE */
        rd8(m, rd32(m, a2 + 0x6Cu) + 0xE4u) != 0u &&                  /* 0x00D1D6 */
        (int16_t)rd16(m, rd32(m, a2 + 0x6Cu) + 0x60u) >= 0) {         /* 0x00D1E0 (no capture reaches it yet) */
        push_long(m, r, a2);                                          /* 0x00D1EA */
        push_word(m, r, 0x69u);                                       /* 0x00D1EC */
        push_long(m, r, 0x0000D1F4u);                                 /* 0x00D1F0 jsr $cc4.w */
        if (Kk_000CC4(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                                /* 0x00D1F4 */
        wr8(m, a5 + 0x3C26u, 0xFFu);                                  /* 0x00D1F6 */
        r->d[0] = set_word(r->d[0], 0x3Bu);                           /* 0x00D1FA */
        dispatch_reaction(m, r);                                      /* 0x00D1FE bra.w $cd80 */
        return 0;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & 0x7Fu));             /* 0x00D202 */
    if (rd8(m, a5 + 0x3C25u) != 0u) {                                 /* 0x00D208 */
        push_word(m, r, 1u);                                          /* 0x00D20E */
        push_long(m, r, 0x0000D216u);                                 /* 0x00D212 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }
    goto L_D218;

L_D216:
    r->a[7] += 2u;                                                    /* 0x00D216 */
L_D218:
    wr16(m, a5 + 0x13A8u, 0x0200u);                                   /* 0x00D218 */
    if ((int8_t)rd8(m, a5 + 0x139Au) >= 0) {                          /* 0x00D21E */
        wr8(m, a5 + 0x139Au, 0xFFu);                                  /* 0x00D224 */
        wr16(m, a2 + 0x64u, 0x1Eu);                                   /* 0x00D228 */
        wr16(m, rd32(m, a2 + 0x6Cu) + 0x64u, 0x1Eu);                  /* 0x00D22E */
        if ((rd8(m, a2 + 3u) & 0x40u) == 0u)                          /* 0x00D238 */
            wr16(m, rd32(m, rd32(m, a2 + 0x6Cu) + 0xAAu), 0u);        /* 0x00D240..0x00D248 */
    }
    push_long(m, r, 0x0000D24Eu);                                     /* 0x00D24A jsr $7c74.w (bare rts) */
    r->a[7] += 4u;
    wr32(m, a2 + 0x38u, 0u);                                          /* 0x00D24E */
    wr32(m, a2 + 0x3Cu, 0x00070000u);                                 /* 0x00D252 */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                 /* 0x00D25A */
    wr32(m, a2 + 0x7Cu, 0u);                                          /* 0x00D262 */
    wr32(m, a2 + 0x80u, 0u);                                          /* 0x00D266 */
    wr16(m, a2 + 0x62u, 0u);                                          /* 0x00D26A */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                         /* 0x00D26E */
    wr16(m, a2 + 0xA8u, 0x20u);                                       /* 0x00D274 */
    if ((int32_t)rd32(m, a2 + 8u) < 0x10000)                          /* 0x00D27A */
        wr32(m, a2 + 8u, 0x10000u);                                   /* 0x00D284 */
    if ((rd8(m, a2 + 0x84u) & 1u) != 0u)                              /* 0x00D28C */
        wr32(m, a2 + 0x34u, 0x00020000u);                             /* 0x00D294 */
    else
        wr32(m, a2 + 0x34u, 0xFFFE0000u);                             /* 0x00D29E */
    goto L_D2BA;

L_690A:
    animation = advance_animation(m, r, 1);
    if (animation != 0)
        return animation < 0 ? -1 : 0;

L_D2A8:
    if ((int32_t)rd32(m, a2 + 8u) <= 0) {                             /* 0x00D2A8 */
        r->d[0] = set_word(r->d[0], rd8(m, a5 + 0x3C26u) != 0u ? 0x3Cu : 0x1Fu); /* 0x00D2C0..0x00D2CE */
        dispatch_reaction(m, r);                                      /* 0x00D2CA / 0x00D2D2 bra.w $cd80 */
        return 0;
    }
    if (rd16(m, a2 + 0x62u) == 6u) {                                  /* 0x00D2AE */
        push_long(m, r, 0x0000D2BAu);                                 /* 0x00D2B6 jsr $e678(pc) */
        if ((int16_t)rd16(m, a2 + 0x60u) >= 0)                        /* 0x00E678 */
            r->a[7] += 4u;                                            /* 0x00E6C2 */
        else if (fighter_sound(m, r, 0x00E6F4u, 0x00E6C0u) < 0)
            return -1;
    }
L_D2BA:
    push_long(m, r, 0x0000D2BEu);                                     /* 0x00D2BA jsr $66de.w */
    animation = advance_animation(m, r, 0);
    if (animation != 0)
        return animation < 0 ? -1 : 0;
    goto L_D2A8;
}
