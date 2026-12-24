/* ROM 0x002A9A: palette fade state handler; wait for queued 0x002EF4 copy completion, then step next fade frame via 0x002A0A or deactivate slot. */
#include "kk_auto.h"

int Kk_002A9A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w, d3w;
    uint8_t steps;

    if ((int16_t)rd16(m, r->a[2] + 6u) > 0) {                      /* 0x002A9A tst.w $6(a2) ; 0x002A9E ble.b $2aa6 */
        wr16(m, r->a[2] + 6u, (uint16_t)(rd16(m, r->a[2] + 6u) - 0x0010u)); /* 0x002AA0 subi.w #$10,$6(a2) */
    }
    d0w = rd16(m, rd32(m, r->a[2] + 0x12u));                       /* 0x002AA6 move.w ([$12,a2]),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == rd16(m, r->a[2] + 0x16u)) {                         /* 0x002AAC cmp.w $16(a2),d0 ; 0x002AB0 beq.b $2a88 */
        r->a[7] += 4u;                                             /* 0x002A88 (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    if ((int8_t)rd8(m, r->a[2] + 0x18u) >= 0) {                    /* 0x002AB2 tst.b $18(a2) ; 0x002AB6 bpl.b $2ad4 */
        wr32(m, r->a[2], 0u);                                      /* 0x002AD4 clr.l (a2) */
        wr16(m, r->a[2] + 4u, 0u);                                 /* 0x002AD6 clr.w $4(a2) */
        r->a[7] += 4u;                                             /* 0x002ADA rts */
        return 0;
    }

    steps = rd8(m, r->a[2] + 0x0Au);                               /* 0x002AB8 subq.b #$1,$a(a2) */
    wr8(m, r->a[2] + 0x0Au, (uint8_t)(steps - 1u));
    if (steps == 0u) {                                             /* 0x002ABC bcs.b $2ad4 */
        wr32(m, r->a[2], 0u);                                      /* 0x002AD4 clr.l (a2) */
        wr16(m, r->a[2] + 4u, 0u);                                 /* 0x002AD6 clr.w $4(a2) */
        r->a[7] += 4u;                                             /* 0x002ADA rts */
        return 0;
    }

    wr32(m, r->a[2], 0x00002AC4u);                                 /* 0x002ABE move.l #$2ac4,(a2) */
    if ((int16_t)rd16(m, r->a[2] + 6u) > 0) {                      /* 0x002AC4 tst.w $6(a2) ; 0x002AC8 ble.w $2a0a */
        wr16(m, r->a[2] + 6u, (uint16_t)(rd16(m, r->a[2] + 6u) - 0x0010u)); /* 0x002ACC subi.w #$10,$6(a2) */
        r->a[7] += 4u;                                             /* 0x002AD2 rts */
        return 0;
    }

    /* 0x002A0A..0x002A98: step palette bytes and re-queue 0x002EF4 */
    d0w = rd16(m, r->a[2] + 0x0Cu);                                /* 0x002A0A move.w $c(a2),d0 */
    wr16(m, r->a[2] + 6u, (uint16_t)(rd16(m, r->a[2] + 6u) + d0w));/* 0x002A0E add.w d0,$6(a2) */
    r->a[3] = r->a[2] + 0x1Au;                                     /* 0x002A12 lea.l $1a(a2),a3 */
    d2w = rd16(m, r->a[2] + 8u);                                   /* 0x002A16 move.w $8(a2),d2 */
    d0w = d2w;                                                     /* 0x002A1A move.w d2,d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x002A1C add.w d0,d0 */
    d2w = (uint16_t)(d2w + d0w);                                   /* 0x002A1E add.w d0,d2 */
    d2w = (uint16_t)(d2w + 2u);                                    /* 0x002A20 addq.w #$2,d2 */
    r->d[3] = rd8(m, r->a[2] + 0x0Bu);                             /* 0x002A22 moveq #$0,d3 ; 0x002A24 move.b $b(a2),d3 */
    d3w = (uint16_t)(r->d[3] & 0xFFFFu);
    r->d[7] = 0u;                                                  /* 0x002A28 moveq #$0,d7 */

    for (;;) {
        uint16_t cur = rd8(m, r->a[3]);                            /* 0x002A2A..0x002A2C */
        uint16_t tgt = rd8(m, r->a[3] + 0xC0u);                    /* 0x002A2E..0x002A30 */
        uint16_t diff = (uint16_t)(cur - tgt);                     /* 0x002A34 sub.w d1,d0 */

        r->d[0] = diff;
        r->d[1] = tgt;
        if (diff == 0u) {                                          /* 0x002A36 bne.b $2a40 */
            r->a[3] += 1u;                                         /* 0x002A38 addq.w #$1,a3 */
        } else {
            uint16_t absd = ((int16_t)diff < 0) ? (uint16_t)(0u - diff) : diff; /* 0x002A40..0x002A44 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | absd;
            if (absd <= d3w) {                                     /* 0x002A46 cmp.w d3,d4 ; 0x002A48 bhi.b $2a4e */
                wr8(m, r->a[3], (uint8_t)tgt);                     /* 0x002A4A move.b d1,(a3)+ */
                r->a[3] += 1u;
            } else {
                uint16_t step = ((int16_t)diff < 0) ? d3w : (uint16_t)(0u - d3w); /* 0x002A4E..0x002A54 */
                r->d[1] = step;
                wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) + (step & 0xFFu))); /* 0x002A56 add.b d1,(a3)+ */
                r->a[3] += 1u;
            }
            r->d[7] = (r->d[7] & 0xFFFFFF00u) | 0xFFu;             /* 0x002A58 st.b d7 */
        }
        d2w = (uint16_t)(d2w - 1u);                                /* 0x002A3A / 0x002A5A dbra d2,$2a2a */
        if (d2w == 0xFFFFu) {
            break;
        }
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;

    wr8(m, r->a[2] + 0x18u, (uint8_t)(r->d[7] & 0xFFu));           /* 0x002A5E move.b d7,$18(a2) */
    wr32(m, r->a[2], 0x00002A68u);                                 /* 0x002A62 move.l #$2a68,(a2) */
    r->d[0] = rd16(m, r->a[2] + 8u);                               /* 0x002A68..0x002A6A */
    r->a[0] = r->a[2] + 0x1Au;                                     /* 0x002A6E lea.l $1a(a2),a0 */
    r->a[1] = rd32(m, r->a[2] + 0x0Eu);                            /* 0x002A72 movea.l $e(a2),a1 */

    push_long(m, r, 0x00002A7Au);                                  /* 0x002A76 jsr $2d8a.w */
    (void)Kk_002D8A(m, r);                                         /* 0 = queued, 1 = queue full; D1.w says the same */
    return Kk_002A7A(m, r);                                        /* 0x002A7A beq.b $2a8a: note the slot, or count the delay down */
}
