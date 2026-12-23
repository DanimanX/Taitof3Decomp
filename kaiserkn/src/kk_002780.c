/* ROM 0x002780: per-frame task that runs up to 8 callbacks: clears the count A5-0x48E, scans the 8 slots
 * at A5-0x1FCA + 0x19A*k (k = 1..8, long at slot start = handler address, used as jsr (d1.w)), calls each
 * non-zero one (counting it in A5-0x48E), then yields one frame (jsr $A86 with word arg 1) and loops. */
#include "kk_auto.h"

/* State handlers stored in the slots (every `move.l #handler,(a1/a2)` of 0x0028AA..0x002BC2). */
static int run_state(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    r->pc = fn;
    switch (fn) {
    case 0x002992u: case 0x0029E4u: return Kk_002992(m, r);
    case 0x0029FAu: case 0x002A68u: return Kk_0029FA(m, r);
    case 0x002A9Au: return Kk_002A9A(m, r);
    case 0x002AC4u: return Kk_002AC4(m, r);
    case 0x002ADCu: case 0x002AF0u: return Kk_002ADC(m, r);
    case 0x002B12u: case 0x002B74u: return Kk_002B12(m, r);
    case 0x002BA4u: return Kk_002BA4(m, r);
    case 0x002BC8u: return Kk_002BC8(m, r);
    default: return -1;                                            /* no other handler is ever stored */
    }
}

int Kk_002780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w;

    switch (r->pc) {
    case 0x002780u: goto L_002780;
    case 0x0027B0u: goto L_0027B0;
    default: return -1;
    }

L_0027B0:
    r->a[7] += 2u;                                                 /* 0x0027B0 addq.l #$2,a7 */
                                                                   /* 0x0027B2 bra.b $2780 */
L_002780:
    wr16(m, a5 - 0x048Eu, 0u);                                     /* 0x002780 clr.w -$48e(a5) */
    r->a[2] = a5 - 0x1FCAu;                                        /* 0x002784 lea.l -$1fca(a5),a2 */
    d7w = 0x0007u;                                                 /* 0x002788 move.w #$7,d7 */
    r->d[7] = set_word(r->d[7], d7w);
scan:
    for (;;) {
        r->a[2] += 0x019Au;                                        /* 0x00278C lea.l $19a(a2),a2 */
        r->d[1] = rd32(m, r->a[2]);                                /* 0x002790 move.l (a2),d1 */
        if (r->d[1] != 0u) {                                       /* 0x002792 dbne d7,$278c (ne: exit) */
            break;
        }
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    if (r->d[1] == 0u) {                                           /* 0x002796 beq.b $27a8 */
yield:
        push_word(m, r, 0x0001u);                                  /* 0x0027A8 move.w #$1,-(a7) */
        push_long(m, r, 0x000027B0u);                              /* 0x0027AC jsr $a86.w (frame yield) */
        r->pc = 0x00000A86u;
        return 0;
    }
    wr16(m, a5 - 0x048Eu, (uint16_t)(rd16(m, a5 - 0x048Eu) + 1u)); /* 0x002798 addq.w #$1,-$48e(a5) */
    push_word(m, r, (uint16_t)r->d[7]);                            /* 0x00279C move.w d7,-(a7) */
    push_long(m, r, 0x0027A2u);                                    /* 0x00279E jsr (d1.w) */
    if (run_state(m, r, r->d[1]) < 0) return -1;
    d7w = rd16(m, r->a[7]);                                        /* 0x0027A2 move.w (a7)+,d7 */
    r->a[7] += 2u;
    d7w = (uint16_t)(d7w - 1u);                                    /* 0x0027A4 subq.w #$1,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if ((d7w & 0x8000u) == 0u) goto scan;                          /* 0x0027A6 bpl.b $278c */
    goto yield;
}
