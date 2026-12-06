/* ROM 0x0F4826: if the command record *(A5-0x7348)[SP+4].w (fields +1/+2/+5,
 * following A0 = record+1) has (A0+5) equal to the per-(type,sub) byte of the
 * channel table A5-0x7219[( (A0)-1 )*8 + (A0+2)], queue sound command 0x690
 * = (A0) (A0+2) (A0+5) <low byte of the SP+4 long> via 0x0F4238 into the
 * 0xC00000 DPRAM ring at index 0xC00480/2 and store the index back doubled.
 * One long argument: high word = command number, low byte = data byte.
 * d0-d1/a0-a2 are saved and restored.
 * Fix: write the missing movem.l d0-d1/a0-a2,-(a7) save (5 longs) and pop it at the rts. */
#include "bb_auto.h"

int Bb_0F4826(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], entry_sp = r->a[7];
    uint32_t sv[5] = { r->d[0], r->d[1], r->a[0], r->a[1], r->a[2] };
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2, d0, d1;

    /* 0x0F4826 movem.l d0-d1/a0-a2,-(a7) */
    push_long(m, r, sv[4]);                     /* A2 at SP-4 */
    push_long(m, r, sv[3]);                     /* A1 at SP-8 */
    push_long(m, r, sv[2]);                     /* A0 at SP-12 */
    push_long(m, r, sv[1]);                     /* D1 at SP-16 */
    push_long(m, r, sv[0]);                     /* D0 at SP-20 */

    d0 = (sv[0] & 0xFFFF0000u) | rd16(m, sp + 0x4u); /* 0x0F482A move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7348u);                 /* 0x0F482E movea.l -$7348(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0F4832 */
    a0 += 1u;                                   /* 0x0F4836 adda.w #$1,a0 */
    d0 = 0;                                     /* 0x0F483A moveq #$0,d0 */
    d0 |= rd8(m, a0);                           /* 0x0F483C move.b (a0),d0 */
    d0 = (uint16_t)(d0 - 1u);                   /* 0x0F483E subi.w #$1,d0 */
    d0 = (uint16_t)(d0 << 3);                   /* 0x0F4842 asl.w #$3,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(rd8(m, a0 + 2u) + (uint8_t)d0); /* 0x0F4844 */
    d0 = (d0 & 0xFFFFFF00u)
       | rd8(m, a5 - 0x7219u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0F4848
                                     * $8de7(a5) is a SIGNED d16: A5-0x7219 */
    if ((uint8_t)d0 == 0u)                      /* 0x0F484E beq.b 0x0F4882 */
        goto out;
    if ((uint8_t)d0 != rd8(m, a0 + 5u))         /* 0x0F4850 cmp.b $5(a0),d0 ; bne */
        goto out;
    a1 = 0x00C00000u;                           /* 0x0F4856 lea $c00000.l,a1 */
    d1 = (sv[1] & 0xFFFF0000u) | rd16(m, a1 + 0x480u); /* 0x0F485C */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 1); /* 0x0F4860 */
    a2 = a5 - 0x72C0u;                          /* 0x0F4862 lea -$72c0(a5),a2 */
    wr16(m, a2, 0x0690u);                       /* 0x0F4866 move.w #$690,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                     /* 0x0F486A move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                /* 0x0F486C */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 5u));                /* 0x0F4870 */
    a2 += 1u;
    wr8(m, a2, rd8(m, sp + 0x7u));             /* 0x0F4874 move.b $1b(a7),(a2)+ */
    a2 += 1u;
    r->d[0] = d0;                               /* 0x0F4878 bsr.w 0x0F4238 */
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[2] = a2;
    push_long(m, r, 0x000F487Cu);
    Bb_0F4238(m, r);
    d1 = r->d[1];
    a1 = r->a[1];
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)d1); /* 0x0F487C */
    wr16(m, a1 + 0x480u, (uint16_t)d1);         /* 0x0F487E move.w d1,$480(a1) */
out:
    r->d[0] = sv[0]; r->d[1] = sv[1];           /* 0x0F4882 movem.l (a7)+ ; 0x0F4886 rts */
    r->a[0] = sv[2]; r->a[1] = sv[3]; r->a[2] = sv[4];
    r->a[7] = entry_sp + 4u;
    return 0;
}
