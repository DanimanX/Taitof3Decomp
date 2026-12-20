/* ROM 0x021AA0: projectile animation task; selects animation table from D0/A2+0x56, loops Kk_0220B6 until A2+0x54!=0, spawns child task 0x66 via Kk_000CC4, yields via 0x000A86, then cleans up via Kk_02218A and exits at 0x000CFE. */
#include "kk_auto.h"

int Kk_021AA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    int rc;

    switch (r->pc) {
    case 0x00021AA0u:
        goto L_021AA0;
    case 0x00021B06u:
        goto L_021B06;
    default:
        return -1;
    }

L_021AA0:
    if ((r->sr & 0x04u) == 0u && (uint16_t)r->d[0] == 1u) {        /* 0x021AA0..0x021AA6 beq.b $21ac0 ; cmpi.w #$1,d0 ; bne.b $21ac0 */
        /* 0x021AA8..0x021ABE (no capture reaches it yet, not counted) */
        r->a[4] = 0x00022606u;                                     /* 0x021AA8 lea.l $22606(pc),a4 */
        wr16(m, a2 + 0x12u, 0x003Au);                              /* 0x021AAC move.w #$3a,$12(a2) */
        if ((int16_t)rd16(m, a2 + 0x56u) >= 3) {                   /* 0x021AB2..0x021AB8 cmpi.w #$3,$56(a2) ; blt.b $21ad0 */
            r->a[4] = 0x0002275Eu;                                 /* 0x021ABA lea.l $2275e(pc),a4 */
        }
    } else {
        r->a[4] = 0x00022564u;                                     /* 0x021AC0 lea.l $22564(pc),a4 */
        if ((int16_t)rd16(m, a2 + 0x56u) >= 3) {                   /* 0x021AC4..0x021ACA cmpi.w #$3,$56(a2) ; blt.b $21ad0 */
            r->a[4] = 0x000226BCu;                                 /* 0x021ACC lea.l $226bc(pc),a4 */
        }
    }

    if (rd16(m, a2 + 0x54u) == 0u) {                               /* 0x021AD0..0x021AD4 tst.w $54(a2) ; bne.b $21adc */
        push_long(m, r, 0x00021ADAu);                              /* 0x021AD6 jsr $220b6(pc) */
        r->pc = 0x000220B6u;
        return Kk_0220B6(m, r);
    }

    /* 0x021ADC..0x021B02 (no capture reaches it yet, not counted) */
    wr16(m, a2 + 0x12u, 0x0014u);                                  /* 0x021ADC move.w #$14,$12(a2) */
    if (rd16(m, a3 + 0x14u) != 6u) {                               /* 0x021AE2..0x021AE8 cmpi.w #$6,$14(a3) ; beq.b $21aee */
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 2u)); /* 0x021AEA addq.w #$2,$12(a2) */
    }
    push_long(m, r, a2);                                           /* 0x021AEE move.l a2,-(a7) */
    push_word(m, r, 0x0066u);                                      /* 0x021AF0 move.w #$66,-(a7) */
    push_long(m, r, 0x00021AF8u);                                  /* 0x021AF4 jsr $cc4.w */
    rc = Kk_000CC4(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 6u;                                                 /* 0x021AF8 addq.l #$6,a7 */
    /* 0x021AFA jsr $22196(pc) -> 0x022196 rts */
    push_word(m, r, 1u);                                           /* 0x021AFE move.w #$1,-(a7) */
    push_long(m, r, 0x00021B06u);                                  /* 0x021B02 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_021B06:
    r->a[7] += 2u;                                                 /* 0x021B06 addq.l #$2,a7 */
    push_long(m, r, 0x00021B0Cu);                                  /* 0x021B08 jsr $2218a(pc) */
    rc = Kk_02218A(m, r);
    if (rc < 0) {
        return rc;
    }
    push_long(m, r, 0x00021B10u);                                  /* 0x021B0C jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
