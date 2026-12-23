/* ROM 0x001718: also translated in this file (lines with its addresses) */
/* ROM 0x0016E2, 0x001718: coin-slot 4 credit pulse and coin-to-credit award into (a2) (4-slot coin mode;
   0x001718 is Ghidra's bogus entry on the final rts, covered here). */
#include "kk_auto.h"

/* ROM 0x001A96: coin-4 stuck-switch timer at A5-0x1E5D. */
static int sub_001A96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x1E70u) == 2u) {                             /* 0x001A96 cmpi.w #$2,-$1e70(a5) ; 0x001A9C bne.b $1aae */
        uint8_t t = (uint8_t)(rd8(m, a5 - 0x1E5Du) + 1u);          /* 0x001A9E addq.b #$1,-$1e5d(a5) */
        wr8(m, a5 - 0x1E5Du, t);
        if (t == 0x1Eu)                                            /* 0x001AA2 cmpi.b #$1e,-$1e5d(a5) ; 0x001AA8 beq.w $1b88 */
            { r->pc = 0x001B88u; return 1; }                       /* the screen "COIN 4  ERROR" (kk_001B88.c), it never comes back */
    } else {
        wr8(m, a5 - 0x1E5Du, 0u);                                  /* 0x001AAE clr.b -$1e5d(a5) */
    }
    r->a[7] += 4u;                                                 /* 0x001AAC / 0x001AB2 rts */
    return 0;
}

int Kk_0016E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x000016E6u);                                  /* 0x0016E2 jsr $1a96(pc) */
    int res = sub_001A96(m, r);
    if (res != 0)
        return res < 0 ? -1 : 0;

    if (rd16(m, a5 - 0x1E70u) == 0u) {                             /* 0x0016E6 cmpi.w #$0,-$1e70(a5) ; 0x0016EC bne.b $1718 */
        wr8(m, a5 - 0x1E59u, (uint8_t)(rd8(m, a5 - 0x1E59u) + 1u)); /* 0x0016EE addq.b #$1,-$1e59(a5) */
        wr8(m, a5 - 0x1E50u, (uint8_t)(rd8(m, a5 - 0x1E50u) + 1u)); /* 0x0016F2 addq.b #$1,-$1e50(a5) */
        push_long(m, r, 0x000016FCu);                              /* 0x0016F6 jsr $97672.l */
        if (Kk_097672(m, r) < 0)
            return -1;

        wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) + 1u));       /* 0x0016FC addq.w #$1,(a3) */
        uint16_t d0_w = rd16(m, r->a[4]);                          /* 0x0016FE move.w (a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
        if (rd16(m, r->a[3]) == d0_w) {                            /* 0x001700 cmp.w (a3),d0 ; 0x001702 bne.b $1718 */
            wr16(m, r->a[3], 0u);                                  /* 0x001704 clr.w (a3) */
            int16_t sum = (int16_t)(rd16(m, r->a[2]) + rd16(m, r->a[4] + 2u)); /* 0x001706 move.w (a2),d0 ; 0x001708 add.w $2(a4),d0 */
            if (sum > 9)                                           /* 0x00170C cmpi.w #$9,d0 ; 0x001710 ble.b $1716 */
                sum = 9;                                           /* 0x001712 move.w #$9,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)sum;
            wr16(m, r->a[2], (uint16_t)sum);                       /* 0x001716 move.w d0,(a2) */
        }
    }
    r->pc = rd32(m, r->a[7]);                                      /* 0x001718 rts */
    r->a[7] += 4u;
    return 0;
}
