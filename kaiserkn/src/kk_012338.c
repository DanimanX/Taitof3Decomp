/* ROM 0x012338: fighter main state init & dispatcher: set return callback A2+0x78=0x01237A, spawn helper tasks 0x1D and 0x1E via Kk_000C3E, dispatch via jump table 0x012392 to 0x005606 (idle/stand) and exit via jmp ($78(A2)). */
#include "kk_auto.h"

int Kk_012338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0w;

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

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x01237A clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x01237E bclr.b #$2,$1(a2) */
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
    if ((rd8(m, a2) & 0x18u) != 0u ||                              /* 0x005606..0x005616 btst #4/$3,0(a2) */
        rd16(m, a2 + 0xA4u) != 0u ||                               /* 0x00561A..0x00561E tst.w $a4(a2) */
        rd16(m, a2 + 0x9Au) != 0u) {                               /* 0x005622..0x005626 tst.w $9a(a2) */
        r->pc = 0x0001242Cu;
        return Kk_01242C(m, r);
    }

    wr16(m, a2 + 0x5Au, 0u);                                       /* 0x00562A clr.w $5a(a2) */
    push_long(m, r, 0x00005632u);                                  /* 0x00562E jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005632 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005636 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00563A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00563E clr.l $40(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x005642 clr.w $98(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005646 clr.w $9a(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x00564A clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x00564E clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005652 clr.w $a2(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005656 move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x00565C move.w $20(a2),$1e(a2) */

    if (rd8(m, a5 + 0x139Au) == 0u) {                              /* 0x005662..0x005666 tst.b $139a(a5) ; beq.b $5676 */
        /* 0x005676 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005668 clr.w $62(a2) */
    push_long(m, r, 0x00005670u);                                  /* 0x00566C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005670 */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005670 movea.l $78(a2),a0 */
    return 0;                                                      /* 0x005674 jmp (a0) (stack untouched) */
}
