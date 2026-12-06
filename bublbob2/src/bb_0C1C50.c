/* ROM 0x0C1C50: initialize enemy slot with palette group 4, timers (0x0C95AA), and mode 1 (0x01BE54).
 * Fixed: model the 0x01BC70 / 0x0C95AA movem saves and the d0 values the ROM leaves at 0x0C1C62/0x0C1C9E. */
#include "bb_auto.h"

/* ROM 0x01BC70: return cached palette slot for group SP+4, or 0 if cache is full.
 * Fixed: save/restore its own movem.l d0-d2/a0,-(a7) frame (SP-16..SP-4). */
static int h_01BC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv2 = r->d[2], sva0 = r->a[0];
    uint16_t group;
    uint8_t slot;

    r->a[7] = sp - 16u;                        /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv0);
    wr32(m, r->a[7] + 4u, sv1);
    wr32(m, r->a[7] + 8u, sv2);
    wr32(m, r->a[7] + 12u, sva0);
    group = rd16(m, r->a[7] + 0x14u);          /* 0x01BC74 */
    slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group); /* 0x01BC78 */

    if (slot == 0u) {                          /* 0x01BC7E */
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u) { /* 0x01BC80-0x01BC8A */
            r->d[0] = sv0; r->d[1] = sv1; r->d[2] = sv2; r->a[0] = sva0;
            r->a[7] = sp + 4u;
            return -1;                         /* 0x01BCC0 Line-A 0xA01F */
        }
        wr16(m, r->a[7] + 0x14u, 0u);          /* 0x01BCD0 */
    } else {
        wr16(m, r->a[7] + 0x14u, slot);        /* 0x01BCCA */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x01BCD6 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                         /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: cycle enemy timer tables into +0x7A and +0x78.
 * Fixed: save/restore its own movem.l d0-d2,-(a7) frame (SP-12..SP-4). */
static void h_0C95AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t i1, i2;
    uint16_t v;

    r->a[7] = sp - 12u;                        /* 0x0C95AA movem.l d0-d2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    i1 = rd8(m, a5 + 0x6EC8u); i2 = rd8(m, a5 + 0x6EC9u);

    if ((int8_t)i1 > 0x14) i1 = 0u;
    if ((int8_t)i2 > 0x14) i2 = 0u;
    v = rd16(m, 0x000C94F4u + 2u * i1);
    if (v & 0x80u) { v = rd16(m, 0x000C94F4u); i1 = 0u; }
    wr16(m, a6 + 0x7Au, v);
    v = rd16(m, 0x000C951Eu + 2u * i2);
    if (v & 0x80u) { v = rd16(m, 0x000C951Eu); i2 = 0u; }
    wr16(m, a6 + 0x78u, v);
    wr8(m, a5 + 0x6EC8u, (uint8_t)(i1 + 1u));
    wr8(m, a5 + 0x6EC9u, (uint8_t)(i2 + 1u));
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0C9606 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                         /* 0x0C960A rts */
}

int Bb_0C1C50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], saved_d0 = r->d[0];
    uint16_t slot, seq;
    uint32_t off;

    push_long(m, r, saved_d0);                 /* 0x0C1C50 movem.l d0,-(a7) */
    push_long(m, r, 0x000C1D02u);              /* 0x0C1C54 pea $c1d02(pc) */
    push_word(m, r, 4u);                       /* 0x0C1C58 move.w #4,-(a7) */
    push_long(m, r, 0x000C1C62u);              /* 0x0C1C5C jsr $1bc70 */
    if (h_01BC70(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                   /* 0x0C1C62 move.w (a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | slot;
    r->a[7] += 6u;                             /* 0x0C1C64 */
    if (slot == 0u) {                          /* 0x0C1C68-0x0C1C6A */
        wr32(m, a6, 0u);                       /* 0x0C1C6E clr.l (a6) */
        goto out;
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)slot);         /* 0x0C1C74 */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);         /* 0x0C1C78 */
    wr16(m, a6 + 4u, 0x14u);                   /* 0x0C1C7C */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0C1C82 */
    seq = rd16(m, a5 + 0x6E7Au);               /* 0x0C1C9A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(seq & 0x3Fu); /* 0x0C1C9E andi.w #$3f,d0 */
    wr16(m, a6 + 0x12u, (uint16_t)(0x100u + (seq & 0x3Fu))); /* 0x0C1C88, 0x0C1C9E-0x0C1CA2 */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x0C1C8E */
    wr16(m, a6 + 0x18u, 0x8082u);              /* 0x0C1C94 */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(seq + 2u)); /* 0x0C1CA6 */
    push_long(m, r, 0x000C1CB0u);              /* 0x0C1CAA jsr $c95aa */
    h_0C95AA(m, r);
    wr16(m, a6 + 0x76u, 0u);                   /* 0x0C1CB0 */
    for (off = 0x60u; off <= 0x68u; ++off)
        wr8(m, a6 + off, 0u);                  /* 0x0C1CB4-0x0C1CCC */
    wr8(m, a6 + 0x60u, (rd8(m, a6) & 2u) ? 1u : 0u); /* 0x0C1CD0-0x0C1CDA */
    wr8(m, a6 + 0x61u, 0u);                    /* 0x0C1CE0 */
    wr8(m, a6 + 0x63u, 0u);                    /* 0x0C1CE4 */
    wr8(m, a6 + 0x62u, 0u);                    /* 0x0C1CE8 */
    push_long(m, r, a6);                       /* 0x0C1CEC */
    push_word(m, r, 1u);                       /* 0x0C1CEE */
    push_long(m, r, 0x000C1CF8u);              /* 0x0C1CF2 jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0C1CF8 */
out:
    r->d[0] = saved_d0;                        /* 0x0C1CFC movem.l (a7)+,d0 */
    r->a[7] += 8u;                             /* +4 movem +4 rts */
    return 0;
}
