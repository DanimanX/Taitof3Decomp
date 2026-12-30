/* ROM 0x003FD0: queue a 0x0789 sound command packet to C00480 ring if sound channel in A5-0x1B54 is active. */
#include "pb_auto.h"

int Pb_003FD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint16_t d0w;
    uint32_t a0, a1, a2;
    uint16_t d1w;
    int rc;

    /* 0x003FD0 movem.l d0-d1/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    sp = r->a[7];

    d0w = rd16(m, sp + 0x18u);                      /* 0x003FD4 move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003FD8 movea.l -$1b5c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003FDC movea.l (a0,d0.w*4),a0 */
    a0 += 1u;                                       /* 0x003FE0 adda.w #$1,a0 */

    d0w = (uint16_t)rd8(m, a0) & 0x007Fu;           /* 0x003FE4..0x003FE8 moveq #$0,d0 ; move.b (a0),d0 ; andi.w #$7f,d0 */
    a1 = a5 - 0x1B54u;                              /* 0x003FEC lea.l -$1b54(a5),a1 */

    if (rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w) != 0u) { /* 0x003FF0..0x003FF4 tst.b (a1,d0.w) ; beq.b $403e */
        a1 = 0x00C00000u;                           /* 0x003FF6 lea.l $c00000.l,a1 */
        d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x003FFC..0x004000 move.w $480(a1),d1 ; lsr.w #$1,d1 */
        r->a[1] = a1;
        r->d[1] = set_word(r->d[1], d1w);

        if ((int8_t)rd8(m, sp + 0x1Du) < 0) {       /* 0x004002..0x004006 tst.b $1d(a7) ; bpl.b $400e */
            wr8(m, sp + 0x1Du, rd8(m, a0 + 1u));    /* 0x004008 move.b $1(a0),$1d(a7) */
        }
        if ((int8_t)rd8(m, sp + 0x1Fu) < 0) {       /* 0x00400E..0x004012 tst.b $1f(a7) ; bpl.b $401a */
            wr8(m, sp + 0x1Fu, rd8(m, a0 + 1u));    /* 0x004014 move.b $1(a0),$1f(a7) */
        }

        a2 = a5 - 0x1AD4u;                          /* 0x00401A lea.l -$1ad4(a5),a2 */
        wr16(m, a2, 0x0789u);                       /* 0x00401E move.w #$789,(a2)+ */
        a2 += 2u;
        wr8(m, a2++, rd8(m, a0));                   /* 0x004022 move.b (a0),(a2)+ */
        wr8(m, a2++, rd8(m, sp + 0x1Du));           /* 0x004024 move.b $1d(a7),(a2)+ */
        wr8(m, a2++, rd8(m, sp + 0x1Fu));           /* 0x004028 move.b $1f(a7),(a2)+ */
        wr8(m, a2++, rd8(m, sp + 0x1Bu));           /* 0x00402C move.b $1b(a7),(a2)+ */
        wr8(m, a2++, 0u);                           /* 0x004030 move.b #$0,(a2)+ */
        r->a[0] = a0;
        r->a[2] = a2;
        r->d[0] = (uint32_t)d0w;

        push_long(m, r, 0x00004038u);               /* 0x004034 bsr.w $3c32 */
        rc = Pb_003C32(m, r);
        if (rc < 0) return rc;

        d1w = (uint16_t)(r->d[1] + r->d[1]);        /* 0x004038 add.w d1,d1 */
        wr16(m, a1 + 0x480u, d1w);                  /* 0x00403A move.w d1,$480(a1) */
    }

    /* 0x00403E movem.l (a7)+,d0-d1/a0-a2 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x004042 rts */
    return 0;
}
