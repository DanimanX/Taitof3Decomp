/* ROM 0x0437D2: task segment; displays "ADD n COIN(S) TO START" / "PUSH 1 OR 2 PLAYER BUTTON" prompt loop (0x0437D2 entry, 0x043852 post-yield resume). */
#include "kk_auto.h"

/* ROM 0x048114: draw NUL-terminated ASCII string at A1 into tilemap backwards from A0 using Kk_04811C. */
static void kk_0437D2_str(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    for (;;) {
        d0w = 0u;                                                  /* 0x048114 clr.w d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d0w = (uint16_t)rd8(m, r->a[1]);                           /* 0x048116 move.b (a1)+,d0 */
        r->a[1] += 1u;
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x048118 bne.b $48112 */
            break;
        }
        push_long(m, r, 0x00048114u);                              /* 0x048112 bsr.b $4811c */
        Kk_04811C(m, r);
    }
    r->a[7] += 4u;                                                 /* 0x04811A rts */
}

int Kk_0437D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint16_t d5w;

    switch (r->pc) {
    case 0x0437D2u:
        goto L_0437D2;
    case 0x043852u:
        goto L_043852;
    default:
        return -1;
    }

L_0437D2:
    if (rd16(m, 0x001FFFFEu) != 2u) {                              /* 0x0437D2..0x0437DA cmpi.w #$2,$1ffffe.l ; bne.w $43866 */
        goto L_043866;
    }

L_0437DE:
    /* 0x0437DE..0x04384E (no capture reaches it yet, not counted) */
    {
        uint8_t d0b = (uint8_t)(rd8(m, a5 + 0x139Fu) | rd8(m, a5 + 0x13A1u)); /* 0x0437DE..0x0437E2 move.b $139f(a5),d0 ; or.b $13a1(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x0437E6 bne.w $43856 */
            goto L_043856;
        }
    }
    if (rd16(m, a5 - 0x1E8Cu) != 0u) {                             /* 0x0437EA..0x0437EE tst.w -$1e8c(a5) ; bne.w $43856 */
        goto L_043856;
    }
    r->a[0] = 0x006103ACu;                                         /* 0x0437F2 lea.l $6103ac.l,a0 */
    r->a[1] = 0x000437B3u;                                         /* 0x0437F8 lea.l $437b3(pc),a1 ("TO START") */
    push_long(m, r, 0x00043802u);                                  /* 0x0437FC jsr $48114.l */
    kk_0437D2_str(m, r);
    r->a[0] = 0x00610450u;                                         /* 0x043802 lea.l $610450.l,a0 */
    r->a[1] = 0x000437A6u;                                         /* 0x043808 lea.l $437a6(pc),a1 ("  ADD ") */
    r->d[0] = set_word(r->d[0], 0xC4C6u);                          /* 0x04380C move.w #$c4c6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x043810 swap d0 */
    push_long(m, r, 0x00043818u);                                  /* 0x043812 jsr $48114.l */
    kk_0437D2_str(m, r);
    d5w = rd16(m, a5 - 0x1E84u);                                   /* 0x043818 move.w -$1e84(a5),d5 */
    d5w = (uint16_t)(d5w - rd16(m, a5 - 0x1E68u));                 /* 0x04381C sub.w -$1e68(a5),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    d0w = (uint16_t)(d5w + 0x0030u);                               /* 0x043820..0x043822 move.w d5,d0 ; addi.w #$30,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0004382Cu);                                  /* 0x043826 jsr $4811c.l */
    Kk_04811C(m, r);
    r->a[1] = 0x000437ADu;                                         /* 0x04382C lea.l $437ad(pc),a1 (" COIN") */
    push_long(m, r, 0x00043836u);                                  /* 0x043830 jsr $48114.l */
    kk_0437D2_str(m, r);
    if (d5w > 1u) {                                                /* 0x043836..0x04383A cmpi.w #$1,d5 ; bls.b $43848 */
        r->d[0] = set_word(r->d[0], 0x0053u);                      /* 0x04383C move.w #$53,d0 ('S') */
        push_long(m, r, 0x00043846u);                              /* 0x043840 jsr $4811c.l */
        Kk_04811C(m, r);
    } else {
        r->a[0] -= 4u;                                             /* 0x043848 clr.l -(a0) */
        wr32(m, r->a[0], 0u);
    }
    push_word(m, r, 1u);                                           /* 0x04384A move.w #$1,-(a7) */
    push_long(m, r, 0x00043852u);                                  /* 0x04384E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_043852:
    /* 0x043852..0x043854 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x043852 addq.l #$2,a7 */
    goto L_0437DE;                                                 /* 0x043854 bra.b $437de */

L_043856:
    /* 0x043856..0x043860 (no capture reaches it yet, not counted) */
    r->a[0] = 0x00610450u;                                         /* 0x043856 lea.l $610450.l,a0 */
    r->a[1] = 0x000437BCu;                                         /* 0x04385C lea.l $437bc(pc),a1 */
    push_long(m, r, 0x00043866u);                                  /* 0x043860 jsr $48114.l */
    kk_0437D2_str(m, r);

L_043866:
    if (rd8(m, a5 - 0x7EF5u) != 0u) {                              /* 0x043866..0x04386A tst.b -$7ef5(a5) ; beq.b $43872 */
        /* 0x04386C (no capture reaches it yet, not counted) */
        r->a[1] = 0x0004377Cu;                                     /* 0x04386C lea.l $4377c(pc),a1 */
    } else {
        r->a[1] = 0x00043752u;                                     /* 0x043872 lea.l $43752(pc),a1 */
    }
    r->a[0] = 0x006104D0u;                                         /* 0x043876 lea.l $6104d0.l,a0 */
    r->d[0] = set_word(r->d[0], 0xC4C6u);                          /* 0x04387C move.w #$c4c6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x043880 swap d0 */
    push_long(m, r, 0x00043888u);                                  /* 0x043882 jsr $48114.l */
    kk_0437D2_str(m, r);
    r->a[0] = 0x006103D0u;                                         /* 0x043888 lea.l $6103d0.l,a0 */
    r->d[0] = set_word(r->d[0], 0xC4C6u);                          /* 0x04388E move.w #$c4c6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x043892 swap d0 */
    push_long(m, r, 0x0004389Au);                                  /* 0x043894 jsr $48114.l */
    kk_0437D2_str(m, r);
    push_long(m, r, 0x0004389Eu);                                  /* 0x04389A jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}
