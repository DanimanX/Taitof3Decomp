/* ROM 0x0374FC: exit to 0x0367D6 when D6 >= 0 and D2.w > 0x40; otherwise enter yielding AI action loops (0x02A8A2/0x02A902/0x02A96A -> 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0374FC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03751Eu: goto L_03751E;
    case 0x037530u: goto L_037530;
    case 0x037558u: goto L_037558;
    case 0x037566u: goto L_037566;
    default: goto L_0374FC;
    }

L_0374FC:
    if ((int32_t)r->d[6] >= 0) goto L_037534;                          /* 0x0374FC tst.l d6; 0x0374FE bpl.w $37534 */
    if ((uint16_t)r->d[2] <= 0x60u) {                                  /* 0x037502 cmpi.w #$60, d2; 0x037506 bhi.b $3750e */
        if ((int16_t)r->d[3] <= 0x50) goto L_037520;                   /* 0x037508 cmpi.w #$50, d3; 0x03750C ble.b $37520 */
    }
    push_long(m, r, 0x037514u);                                        /* 0x03750E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037514 clr.w $58(a2) */
    push_long(m, r, 0x03751Eu);                                        /* 0x037518 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03751E:
    goto L_0374FC;                                                     /* 0x03751E bra.b $374fc */
L_037520:
    if ((r->d[6] & 0x20000000u) == 0u) goto L_03755C;                  /* 0x037520 btst.b #$1d, d6; 0x037524 beq.b $3755c */
    r->d[0] = set_word(r->d[0], 0x34u);                                /* 0x037526 move.w #$34, d0 */
    push_long(m, r, 0x037530u);                                        /* 0x03752A jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_037530:
    return leave(r, 0x0367D6u);                                        /* 0x037530 bra.w $367d6 */
L_037534:
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x0367D6u);         /* 0x037534 cmpi.w #$40, d2; 0x037538 bhi.w $367d6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03753C move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x037540 btst.b #$0, $c(a2); 0x037546 beq.b $3754c */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x037548 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03754C swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x03754E move.w #$8, d0 */
    push_long(m, r, 0x037558u);                                        /* 0x037552 jsr $2a902.l */
    return leave(r, 0x02A902u);
L_037558:
    return leave(r, 0x0367D6u);                                        /* 0x037558 bra.w $367d6 */
L_03755C:
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03755C move.w #$18, d0 */
    push_long(m, r, 0x037566u);                                        /* 0x037560 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_037566:
    return leave(r, 0x0367D6u);                                        /* 0x037566 bra.w $367d6 */
}
