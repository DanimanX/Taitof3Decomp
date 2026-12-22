/* ROM 0x03541E: AI handlers 0x03541E-0x03545D (bhi 0353F0), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_03541E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03545Au: goto L_03545A;
    default: goto L_03541E;
    }

L_03541E:
    if (rd16(m, r->a[3] + 0x5Au) != 0x2Fu) {                           /* 0x03541E cmpi.w #$2f, $5a(a3); 0x035424 beq.w $3544a */
        if (rd16(m, r->a[3] + 0x5Au) != 0x30u) {                       /* 0x035428 cmpi.w #$30, $5a(a3); 0x03542E beq.w $3544a */
            if (rd16(m, r->a[3] + 0x5Au) != 0x31u) {                   /* 0x035432 cmpi.w #$31, $5a(a3); 0x035438 beq.w $3544a */
                if (rd16(m, r->a[3] + 0x5Au) != 0x32u) {               /* 0x03543C cmpi.w #$32, $5a(a3); 0x035442 beq.w $3544a */
                    return leave(r, 0x0337C8u);                        /* 0x035446 bra.w $337c8 */
                }
            }
        }
    }
    push_long(m, r, 0x035450u);                                        /* 0x03544A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x035450 clr.w $58(a2) */
    push_long(m, r, 0x03545Au);                                        /* 0x035454 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03545A:
    goto L_03541E;                                                     /* 0x03545A bra.w $3541e */
}
