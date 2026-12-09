/* ROM 0x04B818: advances an object over a 16-bit path segment (two words at
 * A0, biased by the depth word A4+0x148), then aims it at the target
 * (A4+0x150/0x154): angle byte into A4+0x158, distance into A4+0x15C, and
 * A4+0x164 = ten times the segment height while the segment climbs. */
#include "gl_auto.h"

int Gl_04B818(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t w;

    w = rd16(m, a0);                                     /* 0x04B818 move.w (a0)+,d0 */
    a0 += 2u;
    r->a[0] = a0;
    w = (uint16_t)(w + rd16(m, a4 + 0x148u));            /* 0x04B81A add.w $148(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x146u, w);                             /* 0x04B81E move.w d0,$146(a4) */

    w = rd16(m, a0);                                     /* 0x04B822 move.w (a0)+,d0 */
    a0 += 2u;
    r->a[0] = a0;
    w = (uint16_t)(w + rd16(m, a4 + 0x148u));            /* 0x04B824 add.w $148(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x14Au, w);                             /* 0x04B828 move.w d0,$14a(a4) */
    wr32(m, a4 + 0x14Cu, a0);                            /* 0x04B82C move.l a0,$14c(a4) */

    r->d[2] = rd32(m, a4 + 0x08u);                       /* 0x04B830 move.l $8(a4),d2 */
    r->d[3] = rd32(m, a4 + 0x14u);                       /* 0x04B834 move.l $14(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x150u);                      /* 0x04B838 movem.l $150(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x154u);
    r->d[0] -= r->d[2];                                  /* 0x04B83E sub.l d2,d0 */
    r->d[1] -= r->d[3];                                  /* 0x04B840 sub.l d3,d1 */

    push_long(m, r, 0x0004B846u);                        /* 0x04B842 jsr $4be18(pc) */
    if (Gl_04BE18(m, r) < 0)
        return -1;
    /* 0x04B846 nop */

    w = (uint16_t)((uint16_t)r->d[0] + 0x0020u);         /* 0x04B848 addi.w #$20,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    w = (uint16_t)(w >> 6);                              /* 0x04B84C lsr.w #$6,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr8(m, a4 + 0x158u, (uint8_t)w);                     /* 0x04B84E move.b d0,$158(a4) */
    wr32(m, a4 + 0x15Cu, r->d[1]);                       /* 0x04B852 move.l d1,$15c(a4) */
    wr32(m, a4 + 0x160u, 0u);                            /* 0x04B856 clr.l $160(a4) */

    w = (uint16_t)(rd16(m, a4 + 0x14Au) - rd16(m, a4 + 0x146u)); /* 0x04B85A move.w ; 0x04B85E sub.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w >= 0)                                 /* 0x04B862 bpl.b $4b86e */
        goto l86E;
    w = (uint16_t)(rd16(m, a4 + 0x144u) & 0x00F0u);      /* 0x04B864 move.w $144(a4),d0 ; 0x04B868 andi.w #$f0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w == 0u) {                                       /* 0x04B86C beq.b $4b874 */
        w = rd16(m, a4 + 0x146u);                        /* 0x04B874 move.w $146(a4),d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)w;         /* 0x04B878 ext.l d0 */
        r->d[1] = r->d[0];                               /* 0x04B87A move.l d0,d1 */
        r->d[0] = r->d[0] << 3;                          /* 0x04B87C lsl.l #$3,d0 */
        r->d[1] += r->d[1];                              /* 0x04B87E add.l d1,d1 */
        r->d[0] += r->d[1];                              /* 0x04B880 add.l d1,d0 */
        wr32(m, a4 + 0x164u, r->d[0]);                   /* 0x04B882 move.l d0,$164(a4) */
        r->a[7] = sp + 4u;                               /* 0x04B886 rts */
        return 0;
    }

l86E:
    wr32(m, a4 + 0x164u, 0u);                            /* 0x04B86E clr.l $164(a4) */
    r->a[7] = sp + 4u;                                   /* 0x04B872 rts */
    return 0;
}
