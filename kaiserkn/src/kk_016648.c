/* ROM 0x016648: initialize the fighter's dash and advance it to the first scheduler handoff. */
#include "kk_auto.h"
#include <stdbool.h>

/* ROM 0x0066DE: advance the animation and render it up to the scheduler handoff. */
static int advance_animation(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
}

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t resume)
{
    push_long(m, r, r->d[0]);                       /* 0x01669A / 0x0166F0 */
    r->d[0] = set_word(r->d[0], sound);             /* 0x01669E / 0x0166F4 */
    push_long(m, r, resume);                       /* 0x0166A2 / 0x0166F8 */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x0166A8 / 0x0166FE */
    r->a[7] += 4u;
    return 0;
}

int Kk_016648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x016696u: goto L_016696;                                              /* four strengths, one entry each */
    case 0x01665Cu:
        r->d[5] = 0x40000u;                                       /* 0x01665C */
        r->d[6] = 0x80000u;                                       /* 0x016662 */
        wr16(m, a2 + 0x5Au, 0x50u);                               /* 0x016668..0x01666E */
        goto L_016696;
    case 0x016670u:
        r->d[5] = 0x48000u;                                       /* 0x016670 */
        r->d[6] = 0x90000u;                                       /* 0x016676 */
        wr16(m, a2 + 0x5Au, 0x51u);                               /* 0x01667C..0x016682 */
        goto L_016696;
    case 0x016684u:
        r->d[5] = 0x50000u;                                       /* 0x016684 */
        r->d[6] = 0xA0000u;                                       /* 0x01668A */
        wr16(m, a2 + 0x5Au, 0x52u);                               /* 0x016690 */
        goto L_016696;
    case 0x01676Au: goto L_01676A;                                /* after the frame wait */
    default: break;
    }
    r->d[5] = 0x38000u;                            /* 0x016648 */
    r->d[6] = 0x70000u;                            /* 0x01664E */
    wr16(m, a2 + 0x5Au, 0x4Fu);                   /* 0x016654..0x01665A */
L_016696:
    push_long(m, r, 0x0001669Au);                  /* 0x016696 */
    if (Kk_0066D0(m, r) < 0 || play_sound(m, r, 0x25u, 0x000166A8u) < 0)
        return -1;
    wr32(m, a2 + 0x34u, 0u);                      /* 0x0166AC */
    wr32(m, a2 + 0x38u, 0u);                      /* 0x0166B0 */
    wr32(m, a2 + 0x3Cu, 0u);                      /* 0x0166B4 */
    wr32(m, a2 + 0x40u, 0u);                      /* 0x0166B8 */
    wr16(m, a2 + 0x62u, 0u);                      /* 0x0166BC */
    wr16(m, a2 + 0x9Au, 0u);                      /* 0x0166C0 */
    wr16(m, a2 + 0x54u, 0u);                      /* 0x0166C4 */
    wr16(m, a2 + 0x10u, 0xBu);                    /* 0x0166C8 */
    wr16(m, a2 + 0x6Au, 0xC3u);                   /* 0x0166CE */
    wr16(m, a2 + 0x5Cu, 0xEu);                    /* 0x0166D4 */
    push_long(m, r, 0x000166DEu);                  /* 0x0166DA */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    r->d[7] = 0u;                                 /* 0x0166DE */

    for (;;) {
        bool spawn_effect = true;
        uint32_t speed = rd32(m, a2 + 0x34u);      /* 0x0166E4 / 0x016720 */
        if ((uint16_t)r->d[7] != 0u) {             /* 0x0166E0..0x0166E2 */
            r->d[0] = speed & 0x80000000u ? 0u - speed : speed; /* 0x016720..0x016728 */
            if ((int32_t)r->d[0] <= (int32_t)r->d[5]) {            /* 0x01672A ble.b $16772 */
                r->pc = 0x016772u;                                 /* braking part, see Kk_016772 */
                return 0;
            }
            spawn_effect = true;                                   /* 0x01672C bra.b $16748 */
        } else if (speed != 0u) {                 /* 0x0166E8 */
            if (rd16(m, a2 + 0x5Eu) != 0u) {       /* 0x01672E..0x016732 */
                wr16(m, a2 + 0x5Eu, 0u);          /* 0x016734 */
                wr16(m, a2 + 0x5Au, 0x5Eu);       /* 0x016738 */
                push_long(m, r, 0x00016742u);      /* 0x01673E */
                if (Kk_0066D0(m, r) < 0)
                    return -1;
                wr16(m, a2 + 0x62u, 0u);          /* 0x016742 */
                r->d[7] = UINT32_MAX;             /* 0x016746 */
            }
        } else if (rd8(m, r->a[4] + 6u) != 0u) {   /* 0x0166EA..0x0166EE */
            if (play_sound(m, r, 0x8Fu, 0x000166FEu) < 0)
                return -1;
            wr32(m, a2 + 0x34u, r->d[6]);         /* 0x016702 */
            wr32(m, a2 + 0x38u, 0xFFFFC000u);     /* 0x016706 */
            if (rd8(m, a2 + 0xCu) & 1u) {         /* 0x01670E..0x016714 */
                wr32(m, a2 + 0x34u, 0u - r->d[6]); /* 0x016716 */
                wr32(m, a2 + 0x38u, 0x4000u);     /* 0x01671A..0x01671E */
            }
        } else {
            spawn_effect = false;                /* 0x0166EE */
        }
        if (spawn_effect) {
            uint16_t frame = rd16(m, a2 + 0x62u) & 7u; /* 0x016748..0x01674C */
            r->d[0] = set_word(r->d[0], frame);
            if (frame == 0u) {                     /* 0x016750 */
                r->d[0] = set_word(r->d[0], rd16(m, a2 + 4u)); /* 0x016752 */
                push_long(m, r, r->d[0]);         /* 0x016756 */
                push_word(m, r, 0x26u);           /* 0x016758 */
                push_long(m, r, 0x00016760u);      /* 0x01675C */
                if (Kk_000CC4(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                     /* 0x016760 */
            }
        }
        push_long(m, r, r->d[6]);                   /* 0x016762 movem.l d5-d6,-(a7) */
        push_long(m, r, r->d[5]);
        push_long(m, r, 0x0001676Au);               /* 0x016766 */
        int result = advance_animation(m, r);
        if (result != 0)
            return result < 0 ? -1 : 0;
L_01676A:
        r->d[5] = rd32(m, r->a[7]);                /* 0x01676A */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;                             /* 0x01676E */
    }
}
