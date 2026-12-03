/* ROM 0x0A6B18: update an enemy projectile/effect slot linked to parent A0 = *(A6+0x30). */
#include "bb_auto.h"

/* ROM 0x0A6BAC: oscillate the object's Y position (+0x0A) using the 16-entry delta table at 0x0A6C54. */
static void oscillate_y(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t idx;
    uint32_t d0;

    if ((rd8(m, a6 + 0x23u) & 2u) == 0u) {         /* 0x0A6BAC-0x0A6BB2 */
        if (rd8(m, a6 + 2u) & 2u) {                /* 0x0A6BB4-0x0A6BBA (no capture reaches it yet, not counted) */
            wr8(m, a6 + 0x23u, (uint8_t)(rd8(m, a6 + 0x23u) ^ 2u)); /* 0x0A6C06 */
            r->a[7] += 4u;                         /* 0x0A6C0C */
            return;
        }
        idx = rd8(m, a6 + 0x24u);                  /* 0x0A6BBE-0x0A6BC0 */
        r->a[2] = 0x000A6C54u;                     /* 0x0A6BC4 */
        d0 = rd32(m, r->a[2] + (uint32_t)idx * 4u); /* 0x0A6BCA */
        r->d[0] = d0;
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x0A6BCE */
        wr8(m, a6 + 0x24u, (uint8_t)((rd8(m, a6 + 0x24u) + 1u) & 0x0Fu)); /* 0x0A6BD2-0x0A6BD6 */
        r->a[7] += 4u;                             /* 0x0A6BDC */
        return;
    }
    if (rd8(m, a6 + 2u) & 1u) {                    /* 0x0A6BDE-0x0A6BE4 (no capture reaches it yet, not counted) */
        wr8(m, a6 + 0x23u, (uint8_t)(rd8(m, a6 + 0x23u) ^ 2u)); /* 0x0A6C06 */
        r->a[7] += 4u;                             /* 0x0A6C0C */
        return;
    }
    idx = rd8(m, a6 + 0x24u);                      /* 0x0A6BE6-0x0A6BE8 (no capture reaches it yet, not counted) */
    r->a[2] = 0x000A6C54u;                         /* 0x0A6BEC */
    d0 = rd32(m, r->a[2] + (uint32_t)idx * 4u);    /* 0x0A6BF2 */
    r->d[0] = d0;
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d0); /* 0x0A6BF6 */
    wr8(m, a6 + 0x24u, (uint8_t)((rd8(m, a6 + 0x24u) - 1u) & 0x0Fu)); /* 0x0A6BFA-0x0A6BFE */
    r->a[7] += 4u;                                 /* 0x0A6C04 */
}

int Bb_0A6B18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7], a0;
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t d0;

    wr32(m, sp - 16u, sv_d0);                      /* 0x0A6B18 movem.l d0/a0-a2,-(a7) */
    wr32(m, sp - 12u, sv_a0);
    wr32(m, sp - 8u, sv_a1);
    wr32(m, sp - 4u, sv_a2);
    r->a[7] = sp - 16u;
    a0 = rd32(m, a6 + 0x30u);                      /* 0x0A6B1C */
    r->a[0] = a0;
    if (rd8(m, a0 + 0x77u) == 5u) {                /* 0x0A6B20-0x0A6B26 */
        a0 = rd32(m, a6 + 0x30u);                  /* 0x0A6C0E */
        r->a[0] = a0;
        if (rd32(m, a6 + 0x2Cu) == 0x00040000u) {  /* 0x0A6C12-0x0A6C1A */
            wr32(m, a6, 0u);                       /* 0x0A6C34 */
            wr8(m, a0 + 2u, (uint8_t)(rd8(m, a0 + 2u) & ~0x10u)); /* 0x0A6C36 */
            wr8(m, a0 + 0x64u, (uint8_t)(rd8(m, a0 + 0x64u) & ~0x04u)); /* 0x0A6C3C */
        } else {
            d0 = rd32(m, a6 + 0x2Cu);              /* 0x0A6C1C */
            r->d[0] = d0;
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x0A6C20 */
            wr32(m, a6 + 0x2Cu, rd32(m, a6 + 0x2Cu) + 0x2000u); /* 0x0A6C24 */
            if (rd16(m, a0 + 0x3Eu) == 0u) {       /* 0x0A6C2C-0x0A6C32 (no capture reaches it yet, not counted) */
                wr32(m, a6, 0u);                   /* 0x0A6C34 */
                wr8(m, a0 + 2u, (uint8_t)(rd8(m, a0 + 2u) & ~0x10u)); /* 0x0A6C36 */
                wr8(m, a0 + 0x64u, (uint8_t)(rd8(m, a0 + 0x64u) & ~0x04u)); /* 0x0A6C3C */
            }
        }
        push_long(m, r, a6);                       /* 0x0A6C42 pea (a6) */
        push_long(m, r, 0x000A6C4Au);              /* 0x0A6C44 jsr 0x431ae */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                             /* 0x0A6C4A */
        goto done;
    }
    if (rd8(m, a6 + 0x23u) & 1u)                   /* 0x0A6B2A-0x0A6B30 */
        goto fade_out;
    if (rd8(m, a6 + 1u) & 2u)                      /* 0x0A6B32-0x0A6B38 */
        goto check_parent;
    if (rd8(m, a0 + 0x77u) == 3u) {                /* 0x0A6B3A-0x0A6B40 */
        push_long(m, r, 0x000A6B46u);              /* 0x0A6B42 bsr.w $a6bac */
        oscillate_y(m, r);
    }
    d0 = rd32(m, a6 + 0x2Cu);                      /* 0x0A6B46 */
    r->d[0] = d0;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);       /* 0x0A6B4A */
    if (rd16(m, a0 + 0x3Eu) != 0u)                 /* 0x0A6B4E-0x0A6B54 */
        goto anim_step;

check_parent:
    if (rd8(m, a0 + 0x77u) == 0u || rd8(m, a0 + 0x77u) == 2u) /* 0x0A6B56-0x0A6B62 */
        goto fade_out;
    wr32(m, a6, 0u);                               /* 0x0A6B64 */

anim_step:
    push_long(m, r, a6);                           /* 0x0A6B66 pea (a6) */
    push_long(m, r, 0x000A6B6Eu);                  /* 0x0A6B68 jsr 0x431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0A6B6E */
    goto done;

fade_out:
    if (rd16(m, a0 + 0x3Eu) != 0u) {               /* 0x0A6B88-0x0A6B8E */
        uint8_t t;
        wr8(m, a6 + 0x23u, (uint8_t)(rd8(m, a6 + 0x23u) | 1u)); /* 0x0A6B90 */
        t = (uint8_t)(rd8(m, a6 + 0x25u) + 1u);    /* 0x0A6B96 */
        wr8(m, a6 + 0x25u, t);
        if ((int8_t)t < 0x1E)                      /* 0x0A6B9C-0x0A6BA2 */
            goto done;
    }
    wr32(m, a6, 0u);                               /* 0x0A6BA4 */

done:
    r->d[0] = sv_d0;                               /* 0x0A6BA6 / 0x0A6B72 / 0x0A6C4E movem.l (a7)+ */
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                             /* 0x0A6BAA / 0x0A6B76 / 0x0A6C52 rts */
    return 0;
}
