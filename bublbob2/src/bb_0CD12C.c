/* ROM 0x0CD12C: boss death explosion/fall step; counts down +0x66 timer
 * (when < 0, calls 0x0CC660 reset, switches *(A4) to 0xCC732, reloads HP
 * and sets A5+0x6EE6 from 0x0CC9BA[A5+0x6EF6]); toggles +0 bit 2 when +0x66 <= 0x78;
 * always integrates speed-0x18 angle +0x68(A6) via 0x0BDD3E and increments +0x68. */
#include "bb_auto.h"

/* ROM 0x0D1768: reset boss sub-sprite table state at A5+0x6F0E..0x6F1A. */
static void h_0D1768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F1Au, 5u);                  /* 0x0D1768 */
    wr8(m, a5 + 0x6F0Eu, 0u);                  /* 0x0D176E */
    wr8(m, a5 + 0x6F0Fu, 0u);                  /* 0x0D1772 */
    wr32(m, a5 + 0x6F10u, 0x00610108u);        /* 0x0D1776 */
    wr8(m, a5 + 0x6F14u, 0u);                  /* 0x0D177E */
    wr8(m, a5 + 0x6F16u, 0u);                  /* 0x0D1782 */
    r->a[7] += 4u;                             /* 0x0D1786 rts */
}

/* ROM 0x0CD5FE: load boss HP table 0x0CD626[A5+0xF6] into A5+0x6EEE/0x6EF2/0x6EF0. */
static void h_0CD5FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];
    uint16_t idx = rd16(m, a5 + 0x00F6u);      /* 0x0CD604 */
    uint16_t hp = rd16(m, 0x000CD626u + (uint32_t)(int16_t)idx * 2u); /* 0x0CD608 */

    r->a[7] = sp - 8u;                         /* 0x0CD5FE movem.l d0-d1,-(a7) */
    wr32(m, r->a[7], sv0);
    wr32(m, r->a[7] + 4u, sv1);

    wr16(m, a5 + 0x6EEEu, hp);                 /* 0x0CD610 */
    hp >>= 1;                                  /* 0x0CD614 */
    wr16(m, a5 + 0x6EF2u, hp);                 /* 0x0CD616 */
    hp >>= 1;                                  /* 0x0CD61A */
    wr16(m, a5 + 0x6EF0u, hp);                 /* 0x0CD61C */

    r->d[0] = sv0;                             /* 0x0CD620 movem.l (a7)+,d0-d1 */
    r->d[1] = sv1;
    r->a[7] = sp + 4u;                         /* 0x0CD624 rts */
}

/* ROM 0x0CC660: reset boss phase state, HP, and flags on phase transition. */
static void h_0CC660(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x000CC666u);              /* 0x0CC660 jsr 0x0D1768 */
    h_0D1768(m, r);
    push_long(m, r, 0x000CC66Au);              /* 0x0CC666 bsr.w 0x0CD5FE */
    h_0CD5FE(m, r);

    wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6EEEu)); /* 0x0CC66A */
    wr8(m, a5 + 0x6F1Au, 0u);                  /* 0x0CC670 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u)); /* 0x0CC676 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));  /* 0x0CC67C */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x80u));  /* 0x0CC682 */
    wr8(m, a5 + 0x6EE1u, 0u);                  /* 0x0CC688 */
    wr16(m, a5 + 0x6EE2u, 0u);                 /* 0x0CC68C */
    wr16(m, a5 + 0x6EE4u, 0u);                 /* 0x0CC690 */
    wr16(m, a5 + 0x6EE8u, 0u);                 /* 0x0CC694 */
    wr8(m, a5 + 0x6EF6u, 0u);                  /* 0x0CC698 */
    wr16(m, a5 + 0x6EE6u, 0u);                 /* 0x0CC69C */
    wr16(m, a6 + 0x60u, 0u);                   /* 0x0CC6A0 */
    wr8(m, a6 + 0x62u, 0u);                    /* 0x0CC6A4 */
    wr8(m, a6 + 0x63u, 0u);                    /* 0x0CC6A8 */
    wr16(m, a6 + 0x64u, 0u);                   /* 0x0CC6AC */
    wr16(m, a6 + 0x66u, 0u);                   /* 0x0CC6B0 */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0CC6B4 */
    wr32(m, a6 + 0x6Cu, 0u);                   /* 0x0CC6B8 */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0CC6BC */
    wr8(m, a6 + 0x71u, 0u);                    /* 0x0CC6C0 */
    wr8(m, a6 + 0x72u, 0u);                    /* 0x0CC6C4 */
    wr8(m, a6 + 0x73u, 0u);                    /* 0x0CC6C8 */
    wr8(m, a6 + 0x76u, 0u);                    /* 0x0CC6CC */
    wr8(m, a6 + 0x77u, 0u);                    /* 0x0CC6D0 */
    wr8(m, a6 + 0x74u, 0u);                    /* 0x0CC6D4 */
    wr8(m, a5 + 0x01FBu, 1u);                  /* 0x0CC6D8 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                 /* 0x0CC6DE */
    if (rd8(m, a6) & 0x02u) {                  /* 0x0CC6E4-0x0CC6E8 */
        wr8(m, a6 + 0x62u, 0x80u);             /* 0x0CC6EA */
        wr8(m, a6 + 0x71u, 0u);                /* 0x0CC6F0 */
    } else {
        wr8(m, a6 + 0x62u, 0u);                /* 0x0CC6F6 */
        wr8(m, a6 + 0x71u, 1u);                /* 0x0CC6FC */
    }
    wr8(m, a6 + 0x63u, 0u);                    /* 0x0CC702 */
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EEEu)); /* 0x0CC706 */
    wr16(m, a6 + 0x78u, 0x0140u);              /* 0x0CC70C */
    wr16(m, a6 + 0x64u, 0x0140u);              /* 0x0CC712 */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0CC718 */
    wr8(m, a6 + 0x72u, 0u);                    /* 0x0CC71C */
    wr16(m, a5 + 0x6EE2u, (uint16_t)(rd16(m, a6 + 0x60u) - 3u)); /* 0x0CC720-0x0CC726 */
    wr32(m, a5 + 0x6EEAu, rd32(m, a5 + 0x0272u)); /* 0x0CC72A */
    r->a[7] += 4u;                             /* 0x0CC730 rts */
}

int Bb_0CD12C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x66u) - 1u); /* 0x0CD12C */
    uint8_t ang;
    uint32_t vx, vy;

    wr16(m, a6 + 0x66u, timer);
    if ((int16_t)timer < 0) {                  /* 0x0CD130 bpl */
        uint8_t idx;
        uint16_t v;

        push_long(m, r, 0x000CD136u);          /* 0x0CD132 bsr.w 0x0CC660 */
        h_0CC660(m, r);
        wr32(m, a4, 0x000CC732u);              /* 0x0CD136 */
        wr8(m, a6 + 0x0Eu, 0xAAu);             /* 0x0CD13C */
        wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EF0u)); /* 0x0CD142 */
        wr16(m, a5 + 0x6F0Cu, rd16(m, a6 + 0x60u)); /* 0x0CD148 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));  /* 0x0CD14E */
        wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x10u)); /* 0x0CD152 */
        wr16(m, a5 + 0x6EE8u, 0x00FCu);        /* 0x0CD158 */
        idx = rd8(m, a5 + 0x6EF6u);            /* 0x0CD15E-0x0CD160 */
        v = rd16(m, 0x000CC9BAu + (uint32_t)idx * 2u); /* 0x0CD164 */
        wr16(m, a5 + 0x6EE6u, v);              /* 0x0CD16A */
    }
    if ((int16_t)rd16(m, a6 + 0x66u) <= 0x0078) /* 0x0CD16E-0x0CD174 bgt */
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x04u)); /* 0x0CD176 */

    ang = rd8(m, a6 + 0x68u);                  /* 0x0CD17A-0x0CD17C */
    r->d[0] = (uint32_t)ang;
    push_word(m, r, (uint16_t)ang);            /* 0x0CD180 */
    push_word(m, r, 0x0018u);                  /* 0x0CD182 */
    push_long(m, r, 0u);                       /* 0x0CD186 */
    push_long(m, r, 0u);                       /* 0x0CD18C */
    push_long(m, r, 0x000CD198u);              /* 0x0CD192 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    vx = rd32(m, r->a[7] + 4u);                /* 0x0CD198 */
    vy = rd32(m, r->a[7]);                     /* 0x0CD19C */
    r->d[0] = vx;
    r->d[1] = vy;
    r->a[7] += 0x0Cu;                          /* 0x0CD19E */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);   /* 0x0CD1A2 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy); /* 0x0CD1A6 */
    wr8(m, a6 + 0x68u, (uint8_t)(rd8(m, a6 + 0x68u) + 1u)); /* 0x0CD1AA */
    r->a[7] += 4u;                             /* 0x0CD1AE rts */
    return 0;
}
