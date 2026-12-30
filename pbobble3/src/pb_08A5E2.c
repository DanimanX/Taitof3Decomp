/* ROM 0x08A5E2: append a 16-byte sprite entry + sort key to the sprite sort queue at A5-0x1F4 / A5+0x20C. */
#include "pb_auto.h"

int Pb_08A5E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1;

    push_long(m, r, r->a[6]);                       /* 0x08A5E2 link.w a6, #$0 */
    r->a[6] = r->a[7];

    r->a[7] -= 16u;                                 /* 0x08A5E6 movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    a0 = a5 - 0x01F4u;                              /* 0x08A5EA lea.l -$1f4(a5), a0 */
    a1 = a5 + 0x020Cu;                              /* 0x08A5EE lea.l $20c(a5), a1 */
    d0 = rd16(m, a5 + 0x0A0Cu);                     /* 0x08A5F2 move.w $a0c(a5), d0 */
    if ((int16_t)d0 < 0x0080) {                     /* 0x08A5F6..0x08A5FA cmpi.w #$80, d0 ; bge.b */
        d1 = d0;                                    /* 0x08A5FC move.w d0, d1 */
        d0 <<= 3;                                   /* 0x08A5FE lsl.w #$3, d0 */
        a0 += (uint32_t)(int32_t)(int16_t)d0;       /* 0x08A600 adda.w d0, a0 */
        d0 <<= 1;                                   /* 0x08A602 lsl.w #$1, d0 */
        a1 += (uint32_t)(int32_t)(int16_t)d0;       /* 0x08A604 adda.w d0, a1 */
        wr32(m, a0 + 4u, a1);                       /* 0x08A606 move.l a1, $4(a0) */
        wr16(m, a0, rd16(m, r->a[6] + 0x0016u));    /* 0x08A60A move.w $16(a6), (a0) */
        wr16(m, a0 + 2u, d1);                       /* 0x08A60E move.w d1, $2(a0) */
        a0 = r->a[6] + 8u;                          /* 0x08A612 lea.l $8(a6), a0 */
        wr32(m, a1 + 0u, rd32(m, a0 + 0u));         /* 0x08A616 move.l (a0)+, (a1)+ */
        wr32(m, a1 + 4u, rd32(m, a0 + 4u));         /* 0x08A618 move.l (a0)+, (a1)+ */
        wr32(m, a1 + 8u, rd32(m, a0 + 8u));         /* 0x08A61A move.l (a0)+, (a1)+ */
        wr32(m, a1 + 12u, rd32(m, a0 + 12u));       /* 0x08A61C move.l (a0)+, (a1)+ */
        wr16(m, a5 + 0x0A0Cu, (uint16_t)(rd16(m, a5 + 0x0A0Cu) + 1u)); /* 0x08A61E addq.w #$1, $a0c(a5) */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A622 movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = r->a[6];                              /* 0x08A626 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08A628 rts */
    return 0;
}
