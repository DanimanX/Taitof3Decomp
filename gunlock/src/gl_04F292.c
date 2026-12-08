/* ROM 0x04F292: pick an X target for the object at A4 out of the camera/scroll
 * state at A5, then add the 0x4000F6 shake word (0x3FFF-masked, minus 0x1FFF):
 *
 *   04F292  btst #1,A5-0x34EF (=0x404B11) ; beq 0x04F2AA
 *   04F29C  btst #0 ; bne 0x04F2C4 ; else D0 = A5-0x33E4 (0x404C1C) -> 0x04F302
 *   04F2AA  btst #0 ; bne -> D0 = A5-0x34E4 (0x404B1C) -> 0x04F302
 *   04F2B0  else 0x04F352: D0 = scroll 0x405698 +/- 0x2000 by A4+0x42 bit 0
 *   04F2C4  D0 = 0x404B1C, D2 = 0x404C1C through 0x00B7B6; D1.w < 0x60 ->
 *           D0 = both halves summed, else the sum skips the clamp at 0x04F302
 *   04F302  D4.b = 1 ; D0 = scroll +/- 0x5400 (+/- 0x1C00 when A4+0x41)
 *   04F370  D1.w = (0x4000F6 & 0x3FFF) - 0x1FFF ; D0 += D1 ; rts
 */
#include "gl_auto.h"

int Gl_04F292(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0;

    if ((rd8(m, a5 - 0x34EFu) & 0x02u) != 0u) {    /* 0x04F292 btst.b #1 */
        if ((rd8(m, a5 - 0x34EFu) & 0x01u) != 0u) { /* 0x04F29C btst.b #0 */
            /* 0x04F2C4: midpoint of the two scroll fields via 0x00B7B6 */
            r->d[0] = rd32(m, a5 - 0x34E4u);       /* 0x04F2C4 move.l -$34e4(a5),d0 */
            r->d[1] = 0u;                          /* 0x04F2C8 moveq #$0,d1 */
            r->d[2] = rd32(m, a5 - 0x33E4u);       /* 0x04F2CA move.l -$33e4(a5),d2 */
            r->d[3] = 0u;                          /* 0x04F2CE moveq #$0,d3 */
            push_long(m, r, 0x04F2D6u);            /* 0x04F2D0 jsr $b7b6.l */
            Gl_00B7B6(m, r);
            d0 = (uint32_t)((int32_t)rd32(m, a5 - 0x34E4u) >> 1); /* 0x04F2DE/0x04F2E2 */
            r->d[1] = (uint32_t)((int32_t)rd32(m, a5 - 0x33E4u) >> 1); /* 0x04F2E4/0x04F2E8 */
            r->d[0] = d0 + r->d[1];                /* 0x04F2EA add.l d1,d0 */
            if ((uint16_t)r->d[1] >= 0x0060u) {    /* 0x04F2D6 bcc.w $4f2f0 */
                /* 0x04F2FE bra.w $4f370 (the b7b6 result is not clamped) */
                goto l4F370;
            }
            /* 0x04F2EC bra.w $4f302 */
        } else {
            r->d[0] = rd32(m, a5 - 0x33E4u);       /* 0x04F2BC move.l -$33e4(a5),d0 */
            /* 0x04F2C0 bra.w $4f302 */
        }
    } else {
        if ((rd8(m, a5 - 0x34EFu) & 0x01u) != 0u) { /* 0x04F2AA btst.b #0 */
            r->d[0] = rd32(m, a5 - 0x34E4u);       /* 0x04F2B4 move.l -$34e4(a5),d0 */
            /* 0x04F2B8 bra.w $4f302 */
        } else {
            /* 0x04F352: scroll base +/- 0x2000 */
            r->d[0] = rd32(m, a5 - 0x2968u);       /* 0x04F352 move.l -$2968(a5),d0 */
            if ((rd8(m, a4 + 0x42u) & 0x01u) != 0u) /* 0x04F356 btst.b #0,$42(a4) */
                r->d[0] += 0x2000u;                /* 0x04F360 addi.l #$2000,d0 */
            else
                r->d[0] -= 0x2000u;                /* 0x04F36A subi.l #$2000,d0 */
            goto l4F370;                           /* 0x04F366 bra.w $4f370 */
        }
    }

    /* 0x04F302: clamp against the scroll base */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x01u;    /* 0x04F302 move.b #$1,d4 */
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, a5 - 0x2968u)) { /* 0x04F306 bge.w $4f330 */
        r->d[0] = rd32(m, a5 - 0x2968u) - 0x5400u; /* 0x04F330/0x04F334 */
        if (rd8(m, a4 + 0x41u) != 0u)              /* 0x04F33A cmpi.b #$0,$41(a4) */
            r->d[0] -= 0x1C00u;                    /* 0x04F348 subi.l #$1c00,d0 */
        goto l4F370;                               /* 0x04F344/0x04F34E bra.w */
    }
    r->d[0] = rd32(m, a5 - 0x2968u) + 0x5400u;     /* 0x04F30E/0x04F312 */
    if (rd8(m, a4 + 0x41u) != 0u)                  /* 0x04F318 cmpi.b #$0,$41(a4) */
        r->d[0] += 0x1C00u;                        /* 0x04F326 addi.l #$1c00,d0 */
    /* 0x04F322 bra.w $4f370 */

l4F370:
    r->d[1] = rd16(m, a5 - 0x7F0Au);               /* 0x04F370 move.w -$7f0a(a5),d1 */
    r->d[1] &= 0x00003FFFu;                        /* 0x04F374 andi.l #$3fff,d1 */
    r->d[1] -= 0x00001FFFu;                        /* 0x04F37A subi.l #$1fff,d1 */
    r->d[0] += r->d[1];                            /* 0x04F380 add.l d1,d0 */
    r->a[7] += 4u;                                 /* 0x04F382 rts */
    return 0;
}
