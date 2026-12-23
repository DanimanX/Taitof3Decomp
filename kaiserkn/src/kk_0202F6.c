/* ROM 0x0202F6: fighter dizzy/stun stars task: allocate 3 star slots at A5+0x3EEE (or A5+0x3F6E), animate them via Kk_0203EC and draw via 0x02045A (Kk_003E34), yielding each frame via 0x000A86 until stun clears. */
#include "kk_auto.h"

/* ROM 0x02045A: draw one stun star sprite at (A2+4 + A3+2 + A3+6, A3+4) via tail-call to Kk_003E34. */
static int sKk_02045A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w, d2w, d3w, d5w;

    d0w = rd16(m, a3 + 0x0Eu);                                     /* 0x02045A move.w $e(a3), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d2w = rd16(m, a3 + 0x02u);                                     /* 0x02045E move.w $2(a3), d2 */
    d2w = (uint16_t)(d2w + rd16(m, a2 + 0x04u));                   /* 0x020462 add.w $4(a2), d2 */
    d2w = (uint16_t)(d2w + rd16(m, a3 + 0x06u));                   /* 0x020466 add.w $6(a3), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = rd16(m, a3 + 0x04u);                                     /* 0x02046A move.w $4(a3), d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = ((uint32_t)rd16(m, a3 + 0x08u) << 16) | 0x000Fu;     /* 0x02046E..0x020474 move.w $8(a3), d4 ; swap d4 ; move.w #$f, d4 */
    d5w = (uint16_t)(0x000Eu | rd16(m, a2 + 0x0Cu));               /* 0x020478..0x02047C move.w #$e, d5 ; or.w $c(a2), d5 */
    r->d[5] = set_word(r->d[5], d5w);
    return Kk_003E34(m, r);                                        /* 0x020480 jmp $3e34.w */
}

int Kk_0202F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int16_t stun;

    switch (r->pc) {
    case 0x000202F6u: goto L_0202F6;
    case 0x000203D0u: goto L_0203D0;
    default: return -1;
    }

L_0202F6:
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x0202F6 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = a5 + 0x3EEEu;                                        /* 0x0202F8 lea.l $3eee(a5), a4 */
    if (rd16(m, r->a[2] + 0x14u) != 6u) {                          /* 0x0202FC..0x020302 cmpi.w #6, $14(a2) ; beq $20308 */
        r->a[4] = a5 + 0x3F6Eu;                                    /* 0x020304 lea.l $3f6e(a5), a4 */
    }
    r->a[3] = r->a[4];                                             /* 0x020308 movea.l a4, a3 */
    r->d[0] = 0x00000017u;                                         /* 0x02030A moveq #$17, d0 */
    do {
        wr16(m, r->a[3], 0u);                                      /* 0x02030C clr.w (a3)+ */
        r->a[3] += 2u;
        d0w = (uint16_t)(r->d[0] - 1u);                            /* 0x02030E dbra d0, $2030c */
        r->d[0] = set_word(r->d[0], d0w);
    } while (d0w != 0xFFFFu);

    stun = (int16_t)rd16(m, r->a[2] + 0x88u);                      /* 0x020312 cmpi.w #$100, $88(a2) */
    if (stun < 0x0100) {                                           /* 0x020318 bge $20320 */
        r->a[0] = 0x00020484u;                                     /* 0x02031A..0x02031E lea.l $20484(pc), a0 ; bra.b $20332 */
    } else if (stun < 0x0180) {                                    /* 0x020320..0x020326 cmpi.w #$180, $88(a2) ; bge $2032e */
        r->a[0] = 0x00020492u;                                     /* 0x020328..0x02032C lea.l $20492(pc), a0 ; bra.b $20332 */
    } else {
        r->a[0] = 0x000204A0u;                                     /* 0x02032E lea.l $204a0(pc), a0 */
    }

    r->a[3] = r->a[4];                                             /* 0x020332 movea.l a4, a3 */
    wr32(m, r->a[3] + 0x0Au, r->a[0]);                             /* 0x020334 move.l a0, $a(a3) */
    d0w = rd16(m, r->a[2] + 0x08u);                                /* 0x020338..0x020342 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[3] + 0x04u, (uint16_t)(0x0060u + d0w));
    wr16(m, r->a[3] + 0x08u, 0xFFFFu);                             /* 0x020346 move.w #$ffff, $8(a3) */
    wr16(m, r->a[3] + 0x06u, (uint16_t)r->d[7]);                   /* 0x02034C move.w d7, $6(a3) */

    r->a[3] = r->a[4] + 0x10u;                                     /* 0x020350 lea.l $10(a4), a3 */
    wr32(m, r->a[3] + 0x0Au, r->a[0]);                             /* 0x020354 move.l a0, $a(a3) */
    d0w = rd16(m, r->a[2] + 0x08u);                                /* 0x020358..0x020362 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[3] + 0x04u, (uint16_t)(0x0060u + d0w));
    wr16(m, r->a[3] + 0x08u, 0xFFFFu);                             /* 0x020366 move.w #$ffff, $8(a3) */
    wr16(m, r->a[3] + 0x06u, 0x0018u);                             /* 0x02036C move.w #$18, $6(a3) */
    wr8(m, r->a[3], 0x0Au);                                        /* 0x020372 move.b #$a, (a3) */

    r->a[3] = r->a[4] + 0x20u;                                     /* 0x020376 lea.l $20(a4), a3 */
    wr32(m, r->a[3] + 0x0Au, r->a[0]);                             /* 0x02037A move.l a0, $a(a3) */
    d0w = rd16(m, r->a[2] + 0x08u);                                /* 0x02037E..0x020388 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[3] + 0x04u, (uint16_t)(0x0060u + d0w));
    wr16(m, r->a[3] + 0x08u, 0xFFFFu);                             /* 0x02038C move.w #$ffff, $8(a3) */
    wr16(m, r->a[3] + 0x06u, 0xFFE8u);                             /* 0x020392 move.w #$ffe8, $6(a3) */
    wr8(m, r->a[3], 0x14u);                                        /* 0x020398 move.b #$14, (a3) */

L_02039C:
    r->a[3] = r->a[4];                                             /* 0x02039C movea.l a4, a3 */
    push_long(m, r, 0x000203A2u);                                  /* 0x02039E jsr $203ec(pc) */
    if (Kk_0203EC(m, r) < 0) {
        return -1;
    }
    r->a[3] = r->a[4] + 0x10u;                                     /* 0x0203A2 lea.l $10(a4), a3 */
    push_long(m, r, 0x000203AAu);                                  /* 0x0203A6 jsr $203ec(pc) */
    if (Kk_0203EC(m, r) < 0) {
        return -1;
    }
    r->a[3] = r->a[4] + 0x20u;                                     /* 0x0203AA lea.l $20(a4), a3 */
    push_long(m, r, 0x000203B2u);                                  /* 0x0203AE jsr $203ec(pc) */
    if (Kk_0203EC(m, r) < 0) {
        return -1;
    }

L_0203B2:
    r->a[3] = r->a[4];                                             /* 0x0203B2 movea.l a4, a3 */
    push_long(m, r, 0x000203B8u);                                  /* 0x0203B4 jsr $2045a(pc) */
    if (sKk_02045A(m, r) < 0) {
        return -1;
    }
    r->a[3] = r->a[4] + 0x10u;                                     /* 0x0203B8 lea.l $10(a4), a3 */
    push_long(m, r, 0x000203C0u);                                  /* 0x0203BC jsr $2045a(pc) */
    if (sKk_02045A(m, r) < 0) {
        return -1;
    }
    r->a[3] = r->a[4] + 0x20u;                                     /* 0x0203C0 lea.l $20(a4), a3 */
    push_long(m, r, 0x000203C8u);                                  /* 0x0203C4 jsr $2045a(pc) */
    if (sKk_02045A(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x0203C8 move.w #$1, -(a7) */
    push_long(m, r, 0x000203D0u);                                  /* 0x0203CC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0203D0:
    r->a[7] += 2u;                                                 /* 0x0203D0 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x13A9u) & 0x01u) != 0u) {                    /* 0x0203D2..0x0203D8 btst #0, $13a9(a5) ; bne $203b2 */
        goto L_0203B2;
    }
    if ((rd8(m, r->a[2] + 0x02u) & 0x10u) != 0u &&                 /* 0x0203DA..0x0203E0 btst #4, $2(a2) ; beq $203e8 */
        (int16_t)rd16(m, r->a[2] + 0x88u) > 0) {                   /* 0x0203E2..0x0203E6 tst.w $88(a2) ; bgt $2039c */
        goto L_02039C;
    }
    push_long(m, r, 0x000203ECu);                                  /* 0x0203E8 jsr $cfe.w (the task ends) */
    r->pc = 0x00000CFEu;
    return 0;
}
