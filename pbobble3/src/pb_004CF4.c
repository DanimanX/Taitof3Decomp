/* ROM 0x004CF4: lowercase hex table data and %X formatter handler (004D06..004D54 -> 00504E). */
#include "pb_auto.h"

int Pb_004CF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1 = r->d[1], d2;
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];
    uint32_t a0, a1;
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    /* DATA 0x004CF4-0x004D05: lowercase hex digit table "0123456789abcdef" (read by 004CD2) and "0x" prefix (read by 004CEC). */

    if ((int8_t)(d3 & 0xFFu) < 0) {                 /* 0x004D06 tst.b d3 ; 0x004D08 bpl.b $4d12 */
        d1 = rd32(m, a4);                           /* 0x004D0A move.l (a4)+, d1 */
        a4 += 4u;
        d2 = (uint16_t)d1;                          /* 0x004D0C moveq #$0, d2 ; 0x004D0E move.w d1, d2 */
        r->d[1] = d1;                               /* 0x004D10 bra.b $4d14 */
    } else {
        d2 = rd32(m, a4);                           /* 0x004D12 move.l (a4)+, d2 */
        a4 += 4u;
    }
    r->a[4] = a4;

    if (d2 == 0u) {                                 /* 0x004D14 bne.b $4d28 */
        d1 = 8u;                                    /* 0x004D16 moveq #$8, d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x004D18 and.w d3, d1 */
        if (d1 != 0u && (uint16_t)d5 == 0u) {       /* 0x004D1A beq.b $4d28 ; 0x004D1C tst.w d5 ; 0x004D1E bne.b $4d28 */
            d0 = 0u;                                /* 0x004D20 moveq #$0, d0 */
            d1 = d0;                                /* 0x004D22 move.l d0, d1 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->pc = 0x0000504Eu;                    /* 0x004D24 bra.w $504e */
            return 0;
        }
    }

    a1 = d2;                                        /* 0x004D28 movea.l d2, a1 */
    a0 = a6 - 2u;                                   /* 0x004D2A lea.l -$2(a6), a0 */
    d0 = a0;                                        /* 0x004D2E move.l a0, d0 */
    do {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d2 & 0x000Fu); /* 0x004D30 move.w d2, d1 ; 0x004D32 andi.w #$f, d1 */
        a0 -= 1u;                                   /* 0x004D36 move.b $4d58(pc, d1.w), -(a0) */
        wr8(m, a0, rd8(m, 0x00004D58u + (uint32_t)(uint16_t)d1));
        d2 >>= 4;                                   /* 0x004D3A lsr.l #$4, d2 */
    } while (d2 != 0u);                             /* 0x004D3C bne.b $4d30 */
    d0 -= a0;                                       /* 0x004D3E sub.l a0, d0 */

    d1 = 0x40u;                                     /* 0x004D40 moveq #$40, d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x004D42 and.w d3, d1 */
    if (d1 == 0u) {                                 /* 0x004D44 beq.w $504e */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x0000504Eu;
        return 0;
    }

    d1 = a1;                                        /* 0x004D48 move.l a1, d1 */
    if (d1 == 0u) {                                 /* 0x004D4A beq.w $504e */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x0000504Eu;
        return 0;
    }

    d1 = 2u;                                        /* 0x004D4E moveq #$2, d1 */
    a1 = 0x00004D68u;                               /* 0x004D50 lea.l $4d68(pc), a1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = 0x0000504Eu;                            /* 0x004D54 bra.w $504e */
    return 0;
}
