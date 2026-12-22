/* ROM 0x037378: AI mid/far-range decision handler; picks action code 4/5/6 from D2.w, exits to 0x0367D6 when D2>0x90, D3<=0x48, A3+0x3C<0 and D6>=0, otherwise yields to 0x000A86 via 0x02AA50 or 0x02A770 -> 0x02A8A2. */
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

int Kk_037378(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0373D8u: goto L_0373D8;
    case 0x0373FAu: goto L_0373FA;
    case 0x037408u: goto L_037408;
    default: goto L_037378;
    }

L_037378:
    r->d[0] = 4u;                                                      /* 0x037378 moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x90u) {                                   /* 0x03737A cmpi.w #$90, d2; 0x03737E bls.b $37384 */
        r->d[0] = 5u;                                                  /* 0x037380 moveq #$5, d0 */
        goto L_03738E;                                                 /* 0x037382 bra.b $3738e */
    }
    if ((uint16_t)r->d[2] > 0x70u) goto L_0373DA;                      /* 0x037384 cmpi.w #$70, d2; 0x037388 bhi.b $373da */
    r->d[0] = 6u;                                                      /* 0x03738A moveq #$6, d0 */
    goto L_0373DA;                                                     /* 0x03738C bra.b $373da */
L_03738E:
    if ((int16_t)r->d[3] > 0x48) goto L_0373DA;                        /* 0x03738E cmpi.w #$48, d3; 0x037392 bgt.b $373da */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_0373DA;         /* 0x037394 tst.l $3c(a3); 0x037398 bpl.b $373da */
L_03739A:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x03739A tst.l d6; 0x03739C bpl.w $367d6 */
    if ((uint16_t)r->d[2] > 0x58u) {                                   /* 0x0373A0 cmpi.w #$58, d2; 0x0373A4 bls.b $373c8 */
        if ((uint16_t)r->d[2] < 0x7Eu) {                               /* 0x0373A6 cmpi.w #$7e, d2; 0x0373AA bcc.b $373c8 */
            if ((int16_t)r->d[3] <= 0x18) goto L_0373FE;               /* 0x0373AC cmpi.w #$18, d3; 0x0373B0 ble.w $373fe */
            if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03756Au); /* 0x0373B4 cmpi.w #$6, $5c(a3); 0x0373BA beq.w $3756a */
            if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x03798Cu); /* 0x0373BE cmpi.w #$b, $5c(a3); 0x0373C4 beq.w $3798c */
        }
    }
    push_long(m, r, 0x0373CEu);                                        /* 0x0373C8 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0373CE clr.w $58(a2) */
    push_long(m, r, 0x0373D8u);                                        /* 0x0373D2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0373D8:
    goto L_03739A;                                                     /* 0x0373D8 bra.b $3739a */
L_0373DA:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0373DA swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x0373DC move.w #$22, d0 */
    r->d[1] = r->d[0];                                                 /* 0x0373E0 move.l d0, d1 */
    push_long(m, r, 0x0373E6u);                                        /* 0x0373E2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x0373E6 andi.l #$1, d0 */
    r->d[0] = r->d[0] | r->d[1];                                       /* 0x0373EC or.l d1, d0 */
    r->d[1] = 0x880054u;                                               /* 0x0373EE move.l #$880054, d1 */
    push_long(m, r, 0x0373FAu);                                        /* 0x0373F4 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0373FA:
    return leave(r, 0x0367D6u);                                        /* 0x0373FA bra.w $367d6 */
L_0373FE:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x0373FE move.w #$1d, d0 */
    push_long(m, r, 0x037408u);                                        /* 0x037402 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037408:
    return leave(r, 0x0367D6u);                                        /* 0x037408 bra.w $367d6 */
}
