/* ROM 0x00282E: clear all 8 palette fade tasks via 0x00276A, flush dirty entries in A5-0x48C..A5-0x28D to Palette RAM 0x440000 via DMA queue 0x002D7A, and clear the dirty table. */
#include "kk_auto.h"

/* ROM 0x00276A: clear the 8 palette fade task slots at A5-0x1E30 (stride 0x19A). */
static void sKk_00276A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x1E30u;                               /* 0x00276A lea.l -$1e30(a5), a0 */
    uint16_t d0w = 7u;                                             /* 0x00276E moveq #$7, d0 */

    for (;;) {
        wr32(m, a0, 0u);                                           /* 0x002770 clr.l (a0) */
        wr16(m, a0 + 4u, 0u);                                      /* 0x002772 clr.w $4(a0) */
        a0 += 0x19Au;                                              /* 0x002776 lea.l $19a(a0), a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x00277A dbra d0, $2770 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[0] = 0x0000FFFFu;
    r->a[7] += 4u;                                                 /* 0x00277E rts */
}

/* ROM 0x002C92: find first free 0x12-byte DMA slot in A5-0x28C.. (saving A0-A1 on stack); returns 0 if found (Z=1), 1 if full (Z=0). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 move.l (a7)+, d1 */
    uint32_t a0;
    uint16_t d1w;
    int found = 0;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 movem.l a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1, -(a7) */

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A lea.l -$28c(a5), a0 */
    d1w = 0x000Fu;                                                 /* 0x002C9E moveq #$f, d1 */

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0), a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1, $2ca0 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = (uint32_t)d1w;
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return found ? 0 : 1;
}

/* ROM 0x002D7A: queue DMA copy using handler 0x002E84 into free slot; returns 0 (Z=1) on success, -1 if error, 1 (Z=0) if queue full. */
static int sKk_002D7A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00002D7Eu);                                  /* 0x002D7A jsr $2c92(pc) */
    if (sKk_002C92(m, r) != 0) {                                   /* 0x002D7E bne.w $2c8c */
        /* 0x002C8C (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;
        return 1;
    }

    r->a[1] = 0x00002E84u;                                         /* 0x002D82 lea.l $2e84(pc), a1 */
    rc = Kk_002C70(m, r);                                          /* 0x002D86 bra.w $2c70 */
    if (rc < 0) {
        return -1;
    }
    return 0;
}

/* Returns 1 (r->pc = 0x000A86, resume point 0x00287C) while the DMA queue is full. */
int Kk_00282E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a2;
    uint16_t d0w, d1w, d2w;
    int resumed = 0;

    if (r->pc == 0x00287Cu) {                                      /* resumed after the wait for a free DMA slot */
        r->a[7] += 2u;                                             /* 0x00287C addq.l #$2,a7 */
        sp = r->a[7] + 8u;
        a2 = r->a[2];
        d2w = (uint16_t)r->d[2];
        resumed = 1;
        goto retry;                                                /* 0x00287E bra.b $286e */
    }

    r->a[7] = sp - 8u;                                             /* 0x00282E movem.l d2/a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[2]);

    push_long(m, r, 0x00002836u);                                  /* 0x002832 jsr $276a(pc) */
    sKk_00276A(m, r);

    a2 = a5 - 0x028Cu;                                             /* 0x002836 lea.l -$28c(a5), a2 */
    d2w = 0x01FFu;                                                 /* 0x00283A move.w #$1ff, d2 */

    for (;;) {
        a2 -= 1u;                                                  /* 0x00283E tst.b -(a2) */
        if ((int8_t)rd8(m, a2) < 0) {                              /* 0x002840 dbmi d2, $283e ; 0x002844 bpl.b $2884 */
            int full;
            d0w = (uint16_t)(d2w << 5);                            /* 0x002846..0x002848 move.w d2, d0 ; lsl.w #5, d0 */
            a0 = 0x000A2000u + (uint32_t)(int32_t)(int16_t)d0w;    /* 0x00284A lea.l $9f7b4(pc, d0.w), a0 */
            if (d2w >= 0x0100u) {                                  /* 0x002852..0x002856 cmpi.w #$100, d2 ; bcs.b $2860 */
                a0 = 0x000A0F80u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x002858 lea.l $9e726(pc, d0.w), a0 */
            }
            d1w = (uint16_t)(d2w << 6);                            /* 0x002860..0x002862 move.w d2, d1 ; lsl.w #6, d1 */
            r->a[0] = a0;
            r->a[1] = 0x00440000u + (uint32_t)(int32_t)(int16_t)d1w; /* 0x002864 lea.l $440000(d1.w), a1 */
            r->a[2] = a2;
            r->d[0] = 0x0000000Fu;                                 /* 0x00286C moveq #$f, d0 */
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
retry:

            push_long(m, r, 0x00002872u);                          /* 0x00286E jsr $2d7a.w */
            full = sKk_002D7A(m, r);
            if (full < 0) {
                return -1;
            }
            if (full != 0) {                                       /* 0x002872 beq.b $2880 */
                push_word(m, r, 1u);                               /* 0x002874 move.w #$1,-(a7) */
                push_long(m, r, 0x00287Cu);                        /* 0x002878 jsr $a86.w: wait one frame, then retry */
                r->pc = 0x000A86u;
                return 1;
            }
            d2w = (uint16_t)(d2w - 1u);                            /* 0x002880 dbra d2, $283e */
            if (d2w == 0xFFFFu) {
                break;
            }
        } else {
            d2w = (uint16_t)(d2w - 1u);                            /* 0x002840 dbmi d2, $283e */
            if (d2w == 0xFFFFu) {
                break;
            }
        }
    }

    a0 = a5 - 0x048Cu;                                             /* 0x002884 lea.l -$48c(a5), a0 */
    d0w = 0x01FFu;                                                 /* 0x002888 move.w #$1ff, d0 */
    for (;;) {
        wr8(m, a0, 0u);                                            /* 0x00288C sf.b (a0)+ */
        a0 += 1u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x00288E dbra d0, $288c */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x002892 movem.l (a7)+, d2/a2 */
    r->a[2] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x002896 rts */
    if (resumed) r->pc = rd32(m, sp);
    return 0;
}
