/* ROM 0x0F48EA: if channel (A0)&0x7F is marked in use in the 128-byte table
 * A5-0x7340 (A0 = *(A5-0x7348)[SP+4].w + 1), queue sound command 0x68C =
 * (A0) <byte3 of the SP+4 long> 01 <byte1 of the SP+8 long> through 0x0F4238
 * into the 0xC00000 DPRAM ring (index 0xC00480/2, stored back doubled).
 * Two long arguments: arg1 high word = command number, arg1 low byte and
 * arg2 byte1 = the two data bytes. d0-d1/a0-a2 are saved and restored.
 * Fix: write the missing movem.l d0-d1/a0-a2,-(a7) save (5 longs) and pop it at the rts. */
#include "bb_auto.h"

int Bb_0F48EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], entry_sp = r->a[7];
    uint32_t sv[5] = { r->d[0], r->d[1], r->a[0], r->a[1], r->a[2] };
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2, d0, d1;

    /* 0x0F48EA movem.l d0-d1/a0-a2,-(a7) */
    push_long(m, r, sv[4]);                     /* A2 at SP-4 */
    push_long(m, r, sv[3]);                     /* A1 at SP-8 */
    push_long(m, r, sv[2]);                     /* A0 at SP-12 */
    push_long(m, r, sv[1]);                     /* D1 at SP-16 */
    push_long(m, r, sv[0]);                     /* D0 at SP-20 */

    d0 = (sv[0] & 0xFFFF0000u) | rd16(m, sp + 0x4u); /* 0x0F48EE move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7348u);                 /* 0x0F48F2 movea.l -$7348(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0F48F6 */
    a0 += 1u;                                   /* 0x0F48FA adda.w #$1,a0 */
    d0 = 0;                                     /* 0x0F48FE moveq #$0,d0 */
    d0 |= rd8(m, a0);                           /* 0x0F4900 move.b (a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x007Fu); /* 0x0F4902 andi.w #$7f,d0 */
    a1 = a5 - 0x7340u;                          /* 0x0F4906 lea -$7340(a5),a1 */
    if (rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) == 0u) /* 0x0F490A tst.b ; beq */
        goto out;
    a1 = 0x00C00000u;                           /* 0x0F4910 lea $c00000.l,a1 */
    d1 = (sv[1] & 0xFFFF0000u) | rd16(m, a1 + 0x480u); /* 0x0F4916 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 1); /* 0x0F491A */
    a2 = a5 - 0x72C0u;                          /* 0x0F491C lea -$72c0(a5),a2 */
    wr16(m, a2, 0x068Cu);                       /* 0x0F4920 move.w #$68c,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                     /* 0x0F4924 move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, sp + 0x7u));             /* 0x0F4926 move.b $1b(a7),(a2)+ */
    a2 += 1u;
    wr8(m, a2, 0x01u);                          /* 0x0F492A move.b #$1,(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, sp + 0x9u));             /* 0x0F492E move.b $1d(a7),(a2)+ */
    a2 += 1u;
    r->d[0] = d0;                               /* 0x0F4932 bsr.w 0x0F4238 */
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[2] = a2;
    push_long(m, r, 0x000F4936u);
    Bb_0F4238(m, r);
    d1 = r->d[1];
    a1 = r->a[1];
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)d1); /* 0x0F4936 */
    wr16(m, a1 + 0x480u, (uint16_t)d1);         /* 0x0F4938 move.w d1,$480(a1) */
out:
    r->d[0] = sv[0]; r->d[1] = sv[1];           /* 0x0F493C movem.l (a7)+ ; 0x0F4940 rts */
    r->a[0] = sv[2]; r->a[1] = sv[3]; r->a[2] = sv[4];
    r->a[7] = entry_sp + 4u;
    return 0;
}
