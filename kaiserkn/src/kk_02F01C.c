/* ROM 0x02F01C: choose AI defensive/evasive action code in D1 (D0=0) or -1 in D0 based on projectile proximity (Kk_02ACB4), D6 flags, opponent state A3, and distance D2.w. */
#include "kk_auto.h"

int Kk_02F01C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint16_t d0w;
    uint16_t d2w = (uint16_t)r->d[2];

    push_long(m, r, r->d[1]);                                      /* 0x02F01C movem.l d1,-(a7) */
    push_long(m, r, 0x0002F026u);                                  /* 0x02F020 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x02F026 movem.l (a7)+,d1 */
    r->a[7] += 4u;

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w >= 0 && (int16_t)d0w <= 0x00A0) {             /* 0x02F02A..0x02F032 tst.w d0 ; bmi.b $2f03c ; cmpi.w #$a0,d0 ; bgt.w $2f03c */
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x02F036 moveq #$ff,d1 */
        r->d[0] = 0u;                                              /* 0x02F038 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02F03A rts */
        return 0;
    }

    if ((d6 & (1u << 26)) == 0u && (int32_t)d6 < 0) {              /* 0x02F03C..0x02F044 btst #$1a,d6 ; bne.b $2f060 ; tst.l d6 ; bpl.b $2f060 */
        if (rd32(m, a3 + 0x34u) == 0u ||                           /* 0x02F046..0x02F04A tst.l $34(a3) ; beq.b $2f05a */
            (rd16(m, a3 + 0x58u) != 6u && d2w <= 0x00A0u)) {       /* 0x02F04C..0x02F058 cmpi.w #$6,$58(a3) ; beq.b $2f060 ; cmpi.w #$a0,d2 ; bhi.b $2f060 */
            r->d[1] = 0xFFFFFFFDu;                                 /* 0x02F05A moveq #$fd,d1 */
            r->d[0] = 0u;                                          /* 0x02F05C moveq #$0,d0 */
            r->a[7] += 4u;                                         /* 0x02F05E rts */
            return 0;
        }
    }

    if (rd16(m, a2 + 0x011Eu) == 0u &&                             /* 0x02F060..0x02F064 tst.w $11e(a2) ; bne.w $2f07a */
        (int16_t)d2w >= 0 && d2w <= 0x0040u) {                     /* 0x02F068..0x02F070 tst.w d2 ; bmi.b $2f07a ; cmpi.w #$40,d2 ; bhi.b $2f07a */
        r->d[1] = set_word(r->d[1], 0xFFF4u);                      /* 0x02F072 move.w #$fff4,d1 */
        r->d[0] = 0u;                                              /* 0x02F076 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02F078 rts */
        return 0;
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x02F07A moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x02F07C rts */
    return 0;
}
