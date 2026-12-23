/* DATA 0x0000D4-0x0000E5: inline text "LEVEL 1 INTERRUPT\0", read by jsr $22b2 at 0x0000D0 */
/* ROM 0x0000C2: IRQ1 handler; save D0-D1/D6/A0-A1, print "LEVEL 1 INTERRUPT" backwards into text VRAM at 0x61C63A with attribute 0x8300 via 0x0022B2, restore regs, and stop at RTE (0x0000EA). */
#include "kk_auto.h"

/* ROM 0x0022B2: write NUL-terminated inline string following jsr return address backwards to -(A0) as words using high byte of D6.w, then round return address up to an even boundary. */
static int Kk_0022B2_local(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d6 = r->d[6];
    uint32_t tmp;

    a1 = rd32(m, r->a[7]);                                         /* 0x0022B2 movea.l (a7),a1 */
    for (;;) {
        uint8_t ch = rd8(m, a1++);                                 /* 0x0022B4 move.b (a1)+,d6 */
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                              /* 0x0022B6 beq.b $22bc */
            break;
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }
    tmp = d6;                                                      /* 0x0022BC exg.l d6,a1 */
    d6 = a1;
    a1 = tmp;
    d6 += 1u;                                                      /* 0x0022BE addq.l #$1,d6 */
    d6 &= ~1u;                                                     /* 0x0022C0 bclr.b #$0,d6 */
    wr32(m, r->a[7], d6);                                          /* 0x0022C4 move.l d6,(a7) */
    tmp = d6;                                                      /* 0x0022C6 exg.l d6,a1 */
    d6 = a1;
    a1 = tmp;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
    return 0;
}

int Kk_0000C2(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0000EAu) {                                     /* 0x0000EA rte: format 0 frame, to supervisor mode (from user mode A7 would also change to the USP) */
        r->sr = rd16(m, r->a[7]);
        r->pc = rd32(m, r->a[7] + 2u);
        r->a[7] += 8u;
        return 0;
    }
    /* 0x0000C2  movem.l d0-d1/d6/a0-a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x0000C6  move.w #$8300,d6 */
    r->d[6] = set_word(r->d[6], 0x8300u);
    /* 0x0000CA  lea.l $61c63a.l,a0 */
    r->a[0] = 0x0061C63Au;
    /* 0x0000D0  jsr $22b2.w (inline string "LEVEL 1 INTERRUPT\0" at 0x0000D4..0x0000E5) */
    push_long(m, r, 0x000000D4u);
    Kk_0022B2_local(m, r);

    /* 0x0000E6  movem.l (a7)+,d0-d1/d6/a0-a1 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* exit before the rte */
    r->pc = 0x000000EAu;
    return 0;
}
