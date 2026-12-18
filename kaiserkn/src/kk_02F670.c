/* ROM 0x02F670: roll PRNG byte and dispatch via difficulty/aggression table at 0x02F550 to close-range/anti-air handlers (0x02F6A4..0x02F95A), exiting to 0x02E88C when D6 >= 0. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02F670(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint32_t a0 = 0x0002F550u;                                     /* 0x02F678 lea.l $2f550(pc),a0 */
    uint16_t d0w, d1w, d4w;

    push_long(m, r, 0x0002F674u);                                  /* 0x02F670 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02F674 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x02F67C..0x02F682 move.w $13be(a5),d1 ; asr.w #3,d1 ; andi.w #3,d1 */
    d4w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 4u);                  /* 0x02F686..0x02F68C move.w $13bc(a5),d4 ; add.w d4,d4 ; add.w d4,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x02F68E..0x02F690 add.w d4,d1 ; add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x02F692 sub.w (a0,d1.w),d0 */
        int borrow = (d0w < w);
        d0w = (uint16_t)(d0w - w);
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x02F696 bcs.b $2f69e */
            break;
        }
        a0 += 0x24u;                                               /* 0x02F698..0x02F69C lea.l $24(a0),a0 ; bra.b $2f692 */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x02F69E movea.l $20(a0),a0 */
    r->a[0] = a0;

    switch (a0) {                                                  /* 0x02F6A2 jmp (a0) */
    case 0x0002F6A4u:                                              /* ROM 0x02F6A4 */
    case 0x0002F6BCu:                                              /* ROM 0x02F6BC */
    case 0x0002F782u:                                              /* ROM 0x02F782 */
        if ((int32_t)r->d[6] >= 0) {                               /* 0x02F6A4/0x02F6BC/0x02F782 tst.l d6 ; bpl.w $2e88c */
            return 0;                                              /* exits to 0x02E88C (stack untouched) */
        }
        return -1;

    case 0x0002F6D4u:                                              /* ROM 0x02F6D4 */
        r->d[0] = 4u;                                              /* 0x02F6D4 moveq #$4,d0 */
        if ((uint16_t)r->d[2] <= 0x0090u) {                        /* 0x02F6D6..0x02F6DA cmpi.w #$90,d2 ; bls.b $2f6e0 */
            /* 0x02F6E0 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[0] = 5u;                                              /* 0x02F6DC moveq #$5,d0 */
        if ((int16_t)(uint16_t)r->d[3] > 0x0050) {                 /* 0x02F6EC..0x02F6F0 cmpi.w #$50,d3 ; bgt.b $2f738 */
            return -1;
        }
        if ((int32_t)rd32(m, a3 + 0x3Cu) >= 0) {                   /* 0x02F6F2..0x02F6F6 tst.l $3c(a3) ; bpl.b $2f738 */
            return -1;
        }
        if ((int32_t)r->d[6] >= 0) {                               /* 0x02F6F8..0x02F6FA tst.l d6 ; bpl.w $2e88c */
            return 0;                                              /* exits to 0x02E88C (stack untouched) */
        }
        return -1;

    case 0x0002F95Au:                                              /* ROM 0x02F95A */
        r->d[0] = 4u;                                              /* 0x02F95A moveq #$4,d0 */
        if ((uint16_t)r->d[2] <= 0x0090u) {                        /* 0x02F95C..0x02F960 cmpi.w #$90,d2 ; bls.b $2f966 */
            /* 0x02F966 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[0] = 5u;                                              /* 0x02F962 moveq #$5,d0 */
        if ((int16_t)(uint16_t)r->d[3] > 0x0050) {                 /* 0x02F970..0x02F974 cmpi.w #$50,d3 ; bgt.b $2f97e */
            return -1;
        }
        if ((int32_t)rd32(m, a3 + 0x3Cu) < 0) {                    /* 0x02F976..0x02F97A tst.l $3c(a3) ; bmi.w $2f782 */
            if ((int32_t)r->d[6] >= 0) {                           /* 0x02F782..0x02F784 tst.l d6 ; bpl.w $2e88c */
                return 0;                                          /* exits to 0x02E88C (stack untouched) */
            }
        }
        return -1;

    default:
        /* 0x02F844 / 0x02F918 / 0x02F952 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }
}
