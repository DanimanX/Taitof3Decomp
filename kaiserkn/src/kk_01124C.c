/* ROM 0x01124C: initialize fighter action 0x4E (set X vel to -0x20000, jump to 0x01129A shared body: SFX 0x37/0x94, call 0x0066D0/0x0076F0, negate X vel if facing left, clear Y vel if A4+6==1), then enter 0x0066DE coroutine yield. */
#include "kk_auto.h"

int Kk_01124C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4;

    wr16(m, a2 + 0x5Au, 0x004Eu);                                  /* 0x01124C move.w #$4e, $5a(a2) */
    wr32(m, a2 + 0x34u, 0xFFFE0000u);                              /* 0x011252 move.l #$fffe0000, $34(a2) */
                                                                   /* 0x01125A bra.b $1129a */
    push_long(m, r, 0x0001129Eu);                                  /* 0x01129A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x01129E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0037u);                          /* 0x0112A2 move.w #$37, d0 */
    push_long(m, r, 0x000112ACu);                                  /* 0x0112A6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0112AC movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x0112B0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0094u);                          /* 0x0112B4 move.w #$94, d0 */
    push_long(m, r, 0x000112BEu);                                  /* 0x0112B8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0112BE movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x0112C2 bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0112C8 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x00030000u);                              /* 0x0112CC move.l #$30000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x0112D4 clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x0112D8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0112DE move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x0112E4 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x0112EA clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x0112EE clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x0112F2 clr.w $54(a2) */
    r->d[7] = 0u;                                                  /* 0x0112F6 moveq #$0, d7 */

    push_long(m, r, 0x000112FCu);                                  /* 0x0112F8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x0112FC..0x011302 btst.b #$0, $c(a2) ; bne.b $11308 */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x011304 neg.l $34(a2) */
    }

    a4 = r->a[4];
    if (rd8(m, a4 + 6u) == 1u) {                                   /* 0x011308..0x011312 tst.w d7 (always 0) ; cmpi.b #$1, $6(a4) ; bne.b $11342 */
        wr32(m, a2 + 0x3Cu, 0u);                                   /* 0x011314 clr.l $3c(a2) */
        r->d[7] = 1u;                                              /* 0x011318 moveq #$1, d7 */
    }

    push_long(m, r, 0x00011346u);                                  /* 0x011342 jsr $66de.w (exit boundary) */
    r->pc = 0x000066DEu;
    return 0;
}
