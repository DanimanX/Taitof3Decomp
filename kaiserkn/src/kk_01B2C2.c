/* ROM 0x01B2C2: set fighter anim 0x53 (+0x14 if 0x04F858 returns 1), play sound 0x49, reset motion fields, loop until $5e(A2)!=0, and tail-jump to 0x01A0EA. */
#include "kk_auto.h"

int Kk_01B2C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    switch (r->pc) {
    case 0x01B452u: goto L_01B452;
    case 0x01B370u: goto L_01B370;                                               /* five strengths, one entry each */
    case 0x01B2CEu:
        wr16(m, a2 + 0x5Au, 0x0054u);                              /* 0x01B2CE move.w #$54,$5a(a2) */
        r->d[6] = set_word(r->d[6], 0x0033u);                      /* 0x01B2D4..0x01B2D8 move.w #$33,d6 ; bra.b $1b2fc */
        goto L_01B2FC;
    case 0x01B2DAu:
        wr16(m, a2 + 0x5Au, 0x0055u);                              /* 0x01B2DA move.w #$55,$5a(a2) */
        r->d[6] = set_word(r->d[6], 0x0031u);                      /* 0x01B2E0..0x01B2E4 move.w #$31,d6 ; bra.b $1b2fc */
        goto L_01B2FC;
    case 0x01B2E6u:
        wr16(m, a2 + 0x5Au, 0x0056u);                              /* 0x01B2E6 move.w #$56,$5a(a2) */
        r->d[6] = set_word(r->d[6], 0x002Bu);                      /* 0x01B2EC..0x01B2F0 move.w #$2b,d6 ; bra.b $1b2fc */
        goto L_01B2FC;
    case 0x01B2F2u:
        wr16(m, a2 + 0x5Au, 0x0057u);                              /* 0x01B2F2 move.w #$57,$5a(a2) */
        r->d[6] = set_word(r->d[6], 0x0029u);                      /* 0x01B2F8 move.w #$29,d6 */
        goto L_01B2FC;
    default: break;
    }
    wr16(m, a2 + 0x5Au, 0x0053u);                                  /* 0x01B2C2 move.w #$53,$5a(a2) */
    r->d[6] = set_word(r->d[6], 0x0037u);                          /* 0x01B2C8..0x01B2CC move.w #$37,d6 ; bra.b $1b2fc */

L_01B2FC:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 4u));                 /* 0x01B2FC move.w $4(a2),d0 */
    push_long(m, r, 0x0001B306u);                                  /* 0x01B300 jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if (d0w != 0u) {                                               /* 0x01B306 beq.b $1b316 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x01B308 subq.w #$1,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x01B30A bne.b $1b316 */
            wr16(m, a2 + 0x5Au, (uint16_t)(rd16(m, a2 + 0x5Au) + 0x0014u)); /* 0x01B30C addi.w #$14,$5a(a2) */
            r->a[3] = 0x0001B2B4u;                                 /* 0x01B312 lea.l $1b2b4(pc),a3 */
        }
    }

    push_long(m, r, 0x0001B31Au);                                  /* 0x01B316 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0001B31Eu);                                  /* 0x01B31A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x01B31E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0049u);                          /* 0x01B322 move.w #$49,d0 */
    push_long(m, r, 0x0001B32Cu);                                  /* 0x01B326 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01B32C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Cu, 0x000Fu);                                  /* 0x01B330 move.w #$f,$5c(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x01B336 bclr.b #$2,$3(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x08u));          /* 0x01B33C bclr.b #$3,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01B342 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01B346 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01B34A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01B34E clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01B352 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x01B356 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01B35A move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01B360 clr.w $54(a2) */
    r->a[1] = 0x0001B294u;                                         /* 0x01B364 lea.l $1b294(pc),a1 */
    r->d[7] = 0u;                                                  /* 0x01B368 moveq #$0,d7 */
    wr16(m, a2 + 0x6Au, 0x00A3u);                                  /* 0x01B36A move.w #$a3,$6a(a2) */

L_01B370:
    if (rd16(m, a2 + 0x5Eu) == 0u) {                               /* 0x01B370..0x01B374 tst.w $5e(a2) ; bne.w $1b452 */
        r->pc = 0x0001B378u;
        return Kk_01B378(m, r);                                    /* frame loop body (own file, own captures) */
    }

L_01B452:
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x08u));          /* 0x01B452 bclr.b #$3,$3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x01B458 clr.w $5e(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x01B45C clr.w $5c(a2) */
    r->pc = 0x0001A0EAu;
    return 0;                                                      /* 0x01B460 bra.w $1a0ea (exit) */
}
