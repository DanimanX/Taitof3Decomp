/* ROM 0x012338: fighter main state init & dispatcher: set return callback A2+0x78=0x01237A, spawn helper tasks 0x1D and 0x1E via Kk_000C3E, dispatch via jump table 0x012392 to 0x005606 (idle/stand) and exit via jmp ($78(A2)). */
#include "kk_auto.h"

int Kk_012338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0, a1;
    uint16_t d0w;

    if (r->pc == 0x012384u) goto L_012384;                         /* the states come back here (bra/bpl) */
    if (r->pc == 0x0001237Au) goto L_01237A;                       /* jmp ([$78, a2]): back from an action */
    a0 = 0x0001237Au;                                              /* 0x012338 lea.l $1237a(pc),a0 */
    wr32(m, a2 + 0x78u, a0);                                       /* 0x01233C move.l a0,$78(a2) */

    a0 = rd32(m, a2 + 0x2Cu);                                      /* 0x012340 movea.l $2c(a2),a0 */
    wr32(m, a0 + 0x2Cu, a2);                                       /* 0x012344 move.l a2,$2c(a0) */
    wr16(m, a0 + 4u, rd16(m, a2 + 4u));                            /* 0x012348 move.w $4(a2),$4(a0) */
    wr16(m, a0 + 8u, 0x0070u);                                     /* 0x01234E move.w #$70,$8(a0) */
    r->a[0] = a0;
    push_long(m, r, a0);                                           /* 0x012354 move.l a0,-(a7) */
    push_word(m, r, 0x001Du);                                      /* 0x012356 move.w #$1d,-(a7) */
    push_long(m, r, 0x0001235Eu);                                  /* 0x01235A jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x01235E addq.l #$6,a7 */

    a1 = rd32(m, a2 + 0x30u);                                      /* 0x012360 movea.l $30(a2),a1 */
    wr32(m, a1 + 0x2Cu, a2);                                       /* 0x012364 move.l a2,$2c(a1) */
    wr16(m, a1 + 4u, rd16(m, a2 + 4u));                            /* 0x012368 move.w $4(a2),$4(a1) */
    r->a[1] = a1;
    push_long(m, r, a1);                                           /* 0x01236E move.l a1,-(a7) */
    push_word(m, r, 0x001Eu);                                      /* 0x012370 move.w #$1e,-(a7) */
    push_long(m, r, 0x00012378u);                                  /* 0x012374 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x012378 addq.l #$6,a7 */

L_01237A:
    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x01237A clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x01237E bclr.b #$2,$1(a2) */
L_012384:
    d0w = rd16(m, a2 + 0x58u);                                     /* 0x012384 move.w $58(a2),d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x012388 add.w d0,d0 */
    d0w = rd16(m, 0x00012392u + (uint32_t)(int32_t)(int16_t)d0w);  /* 0x01238A move.w $12392(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x01238E jmp $12392(pc,d0.w) */
    if ((uint32_t)(0x00012392 + (int32_t)(int16_t)d0w) != 0x0001242Cu) {
        r->pc = (uint32_t)(0x00012392 + (int32_t)(int16_t)d0w);    /* the other actions are own routines */
        return 0;
    }

    /* 0x01242C jmp $5606.w */
    r->pc = 0x0001242Cu;                                           /* the stand action (0x005606) */
    return Kk_01242C(m, r);
}
