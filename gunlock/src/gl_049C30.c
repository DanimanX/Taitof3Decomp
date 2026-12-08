/* ROM 0x049C30: spawn one child of the object at A4 from an 0x80-byte pool
 * slot (0x03A51A with type 9): copy the caller position minus the object's
 * first two position words into the slot, seed its velocity from D5 and
 * 0x1000 through 0x04B638, play sound 0x22 and return D0 = 0xFF. Returns 0
 * (and does nothing) when the game is paused/pool is off or no slot is free.
 *
 *   049C30  tst.b A5-0x34EF ; beq 0x049C76      (paused)
 *   049C36  tst.b A5-0x5CE4 ; bne 0x049C76      (slot pool off)
 *   049C3C  D3 = 9 ; A1 = 0x03A51A() ; A1 == 0 -> 0x049C76
 *   049C46  A1+0x60 = A0 ; D0/D1 -= (A0)+ / (A0) ; A1+0x64 = D0/D1
 *   049C54  D0.b = D5.b, D1.w = 0x1000 ; 0x04B638 ; A1+0x18 = D0/D1
 *   049C66  0x0B562A(0x22) ; D0 = 0xFF ; rts
 */
#include "gl_auto.h"

/* ROM 0x0B562A: pool/credit gate around the sound dispatch 0x0B5644 (not
 * translated: reaching it returns -1). */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u)     /* 0x0B562A tst.b -$5d1c(a5) */
        goto tail;
    if (rd8(m, a5 - 0x5D50u) == 0u)                /* 0x0B5630 tst.b -$5d50(a5) */
        goto rts;
    if (rd8(m, a5 - 0x5CF7u) != 0u)                /* 0x0B5636 tst.b -$5cf7(a5) */
        goto tail;
rts:
    r->a[7] += 4u;                                 /* 0x0B563C rts */
    return 0;
tail:
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {    /* 0x0B563E FUN_000b563e */
        r->a[7] += 4u;                             /* 0x0B5642 bmi.b $b563c */
        return 0;
    }
    return -1;                                     /* 0x0B5644 not translated */
}

/* ROM 0x03A51A: take a free 0x80-byte slot from 0x418A08 forward or 0x419A08
 * backward (bit 7 of the byte NOTed at A5+0x620A), store type D3.w, the
 * handler 0x039434[D3], D0-D2 at +8, D4 at +0x40 and clear the counters.
 * A1 = the slot or 0. D7 is saved/restored on the stack like the ROM. */
static int s03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t nb;
    uint16_t d7;

    r->a[7] -= 4u;                                 /* 0x03A51A move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);           /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {                      /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                          /* 0x03A540 lea.l $419a08.l,a1 */
        d7 = 0x001Fu;                              /* 0x03A546 move.w #$1f,d7 */
        for (;;) {
            a1 -= 0x80u;                           /* 0x03A54A lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u)                 /* 0x03A54E tst.w (a1) */
                goto found;
            d7 = (uint16_t)(d7 - 1u);              /* 0x03A552 dbra d7,$3a54a */
            if (d7 == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);        /* 0x03A556 move.l (a7)+,d7 */
                r->a[7] += 4u;
                r->a[1] = 0u;                      /* 0x03A558 suba.l a1,a1 */
                r->a[7] += 4u;                     /* 0x03A55C rts */
                return 0;
            }
        }
    }

    a1 = 0x00418A08u;                              /* 0x03A522 lea.l $418a08.l,a1 */
    d7 = 0x001Fu;                                  /* 0x03A528 move.w #$1f,d7 */
    for (;;) {
        if (rd16(m, a1) == 0u)                     /* 0x03A52C tst.w (a1) */
            goto found;
        a1 += 0x80u;                               /* 0x03A530 lea.l $80(a1),a1 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x03A534 dbra d7,$3a52c */
        if (d7 == 0xFFFFu) {
            r->d[7] = rd32(m, r->a[7]);            /* 0x03A538 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                          /* 0x03A53A suba.l a1,a1 */
            r->a[7] += 4u;                         /* 0x03A53E rts */
            return 0;
        }
    }

found:
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x03A55E move.w d3,(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x00039434u +   /* 0x03A560 move.l $eed2(...),$4(a1) */
        (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                  /* 0x03A568 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A56E move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A572 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A576 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A57E move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A584 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A58A move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x03A58E rts */
    return 0;
}

int Gl_049C30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    if (rd8(m, a5 - 0x34EFu) == 0u)                /* 0x049C30 tst.b -$34ef(a5) */
        goto l49C76;
    if (rd8(m, a5 - 0x5CE4u) != 0u)                /* 0x049C36 tst.b -$5ce4(a5) */
        goto l49C76;

    r->d[3] = 0x00000009u;                         /* 0x049C3C moveq #$9,d3 */
    push_long(m, r, 0x049C44u);                    /* 0x049C3E jsr $3a51a.l */
    s03A51A(m, r);
    a1 = r->a[1];
    if (a1 == 0u)                                  /* 0x049C44 beq.b $49c76 */
        goto l49C76;

    wr32(m, a1 + 0x60u, r->a[0]);                  /* 0x049C46 move.l a0,$60(a1) */
    r->d[0] -= rd32(m, r->a[0]);                   /* 0x049C4A sub.l (a0)+,d0 */
    r->a[0] += 4u;
    r->d[1] -= rd32(m, r->a[0]);                   /* 0x049C4C sub.l (a0),d1 */
    wr32(m, a1 + 0x64u, r->d[0]);                  /* 0x049C4E movem.l d0-d1,$64(a1) */
    wr32(m, a1 + 0x68u, r->d[1]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5]; /* 0x049C54 move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x1000u;   /* 0x049C56 move.w #$1000,d1 */
    push_long(m, r, 0x049C60u);                    /* 0x049C5A jsr $4b638.l */
    Gl_04B638(m, r);
    wr32(m, a1 + 0x18u, r->d[0]);                  /* 0x049C60 movem.l d0-d1,$18(a1) */
    wr32(m, a1 + 0x1Cu, r->d[1]);

    push_word(m, r, 0x0022u);                      /* 0x049C66 move.w #$22,-(a7) */
    push_long(m, r, 0x049C70u);                    /* 0x049C6A jsr $b562a.l */
    if (s0B562A(m, r) < 0)
        return -1;                                 /* 0x0B5644 not translated */
    r->a[7] += 2u;                                 /* 0x049C70 addq.l #$2,a7 */

    r->d[0] = 0xFFFFFFFFu;                         /* 0x049C72 moveq #$ff,d0 */
    r->a[7] += 4u;                                 /* 0x049C74 rts */
    return 0;

l49C76:
    r->d[0] = 0u;                                  /* 0x049C76 moveq #$0,d0 */
    r->a[7] += 4u;                                 /* 0x049C78 rts */
    return 0;
}
