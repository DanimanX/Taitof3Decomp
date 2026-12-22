/* ROM 0x011500: rush 0x011474, part of its frame loop: brake at speed 8, then the after-image sprite (odd/even frames) */
#include "kk_auto.h"

int Kk_011500(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x011516u: goto L_011516;
    case 0x011528u: goto L_011528;
    default: goto L_011500;
    }
L_011500:
    r->d[0] = rd32(m, a2 + 0x34u);                                     /* 0x011500 move.l $34(a2), d0 */
    if ((int32_t)r->d[0] >= 0) goto L_011508;                          /* 0x011504 bpl.b $11508 */
    r->d[0] = 0u - r->d[0];                                            /* 0x011506 neg.l d0 */
L_011508:
    if ((int32_t)r->d[0] < 0x80000) goto L_011528;                     /* 0x011508..0x01150E cmpi.l #$80000, d0 ; blt.b $11528 */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x011510 neg.l $38(a2) */
    r->d[7] = 0x1u;                                                    /* 0x011514 moveq #$1, d7 */
L_011516:
    if (rd32(m, a2 + 0x34u) != 0u) goto L_011528;                      /* 0x011516..0x01151A tst.l $34(a2) ; bne.b $11528 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01151C clr.l $38(a2) */
    r->a[4] += 0x10u;                                                  /* 0x011520 lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x011524 clr.w $62(a2) */
L_011528:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x011528 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01152C adda.w #$a, a0 */
    if ((r->d[6] & 0x01u) != 0u) goto L_011562;                        /* 0x011530..0x011534 btst.b #$0, d6 ; bne.b $11562 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x011536 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01153A add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01153E move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC8u));                  /* 0x011540 move.w $c8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x011544 sub.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x34u))); /* 0x011548 sub.w $34(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01154C move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01154E move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x011552 move.w #$9, (a0)+ */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x12u));                  /* 0x011556 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, a2 + 0x0Cu))); /* 0x01155A or.w $c(a2), d5 */
    wr16(m, r->a[0], (uint16_t)r->d[5]); r->a[0] += 2u;                /* 0x01155E..0x011560 move.w d5, (a0)+ ; bra.b $1158c */
    r->pc = 0x01158Cu; return 0;
L_011562:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x011562 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x011566 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01156A move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xCEu));                  /* 0x01156C move.w $ce(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x011570 sub.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x34u))); /* 0x011574 sub.w $34(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x011578 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01157A move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x01157E move.w #$9, (a0)+ */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x12u));                  /* 0x011582 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, a2 + 0x0Cu))); /* 0x011586 or.w $c(a2), d5 */
    wr16(m, r->a[0], (uint16_t)r->d[5]);                               /* 0x01158A move.w d5, (a0) */
    r->pc = 0x01158Cu; return 0;
}
