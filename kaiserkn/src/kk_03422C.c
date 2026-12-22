/* ROM 0x03422C: AI action entry; writes 1 to A2+0x58 and calls 0x02A8A2 (task yield). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03422C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034238u: goto L_034238;
    case 0x034256u: goto L_034256;
    case 0x03428Eu: goto L_03428E;
    case 0x03429Cu: goto L_03429C;
    default: goto L_03422C;
    }

L_03422C:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03422C move.w #$1, $58(a2) */
    push_long(m, r, 0x034238u);                                        /* 0x034232 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_034238:
    if ((uint16_t)r->d[2] >= 0x40u) {                                  /* 0x034238 cmpi.w #$40, d2; 0x03423C bcs.b $34246 */
        if ((r->d[6] & 0x80000000u) != 0u) goto L_03425E;              /* 0x03423E btst.b #$1f, d6; 0x034242 bne.w $3425e */
    }
L_034246:
    push_long(m, r, 0x03424Cu);                                        /* 0x034246 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03424C clr.w $58(a2) */
    push_long(m, r, 0x034256u);                                        /* 0x034250 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_034256:
    if ((r->d[6] & 0x80000000u) != 0u) goto L_034246;                  /* 0x034256 btst.b #$1f, d6; 0x03425A bne.w $34246 */
L_03425E:
    push_long(m, r, 0x034264u);                                        /* 0x03425E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x034264 beq.w $337c8 */
    if ((uint16_t)r->d[2] < 0x4Eu) return leave(r, 0x033ADCu);         /* 0x034268 cmpi.w #$4e, d2; 0x03426C bcs.w $33adc */
    if ((uint16_t)r->d[2] < 0x55u) goto L_034292;                      /* 0x034270 cmpi.w #$55, d2; 0x034274 bcs.w $34292 */
    if ((uint16_t)r->d[2] <= 0x90u) {                                  /* 0x034278 cmpi.w #$90, d2; 0x03427C bhi.w $34284 */
        return leave(r, 0x0337C8u);                                    /* 0x034280 bra.w $337c8 */
    }
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x034284 move.w #$1f, d0 */
    push_long(m, r, 0x03428Eu);                                        /* 0x034288 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_03428E:
    return leave(r, 0x0337C8u);                                        /* 0x03428E bra.w $337c8 */
L_034292:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x034292 move.w #$33, d0 */
    push_long(m, r, 0x03429Cu);                                        /* 0x034296 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_03429C:
    return leave(r, 0x0337C8u);                                        /* 0x03429C bra.w $337c8 */
}
