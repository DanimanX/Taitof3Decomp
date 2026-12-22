/* ROM 0x02CC12: */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

static int entry_02CC12(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02CC72u: goto L_02CC72;
    case 0x02CC94u: goto L_02CC94;
    case 0x02CCA2u: goto L_02CCA2;
    case 0x02CCA6u: goto L_02CCA6;          /* entered by a branch from another fragment */
    default: break;
    }
    r->d[0] = 4u;                                                    /* 0x02CC12 moveq #$4, d0 */
    if ((uint16_t)r->d[2] <= 0x85u) goto L_02CC1E;                   /* 0x02CC14 cmpi.w #$85, d2 ; 0x02CC18 bls.b $2cc1e */
    r->d[0] = 5u;                                                    /* 0x02CC1A moveq #$5, d0 */
    goto L_02CC28;                                                   /* 0x02CC1C bra.b $2cc28 */
L_02CC1E:
    if ((uint16_t)r->d[2] > 0x70u) goto L_02CC74;                    /* 0x02CC1E cmpi.w #$70, d2 ; 0x02CC22 bhi.b $2cc74 */
    r->d[0] = 6u;                                                    /* 0x02CC24 moveq #$6, d0 */
    goto L_02CC74;                                                   /* 0x02CC26 bra.b $2cc74 */
L_02CC28:
    if ((int16_t)r->d[3] > 0x48) goto L_02CC74;                      /* 0x02CC28 cmpi.w #$48, d3 ; 0x02CC2C bgt.b $2cc74 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_02CC74;       /* 0x02CC2E tst.l $3c(a3) ; 0x02CC32 bpl.b $2cc74 */
L_02CC34:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02CC34 tst.l d6 ; 0x02CC36 bpl.w $2c068 */
    if ((uint16_t)r->d[2] <= 0x58u) goto L_02CC62;                   /* 0x02CC3A cmpi.w #$58, d2 ; 0x02CC3E bls.b $2cc62 */
    if ((uint16_t)r->d[2] >= 0x7Eu) goto L_02CC62;                   /* 0x02CC40 cmpi.w #$7e, d2 ; 0x02CC44 bcc.b $2cc62 */
    if ((int16_t)r->d[3] <= 0x18) goto L_02CC98;                     /* 0x02CC46 cmpi.w #$18, d3 ; 0x02CC4A ble.w $2cc98 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) { r->pc = 0x02CE8Cu; return 0; } /* 0x02CC4E cmpi.w #$6, $5c(a3) ; 0x02CC54 beq.w $2ce8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) { r->pc = 0x02D346u; return 0; } /* 0x02CC58 cmpi.w #$b, $5c(a3) ; 0x02CC5E beq.w $2d346 */
L_02CC62:
    CALL(Kk_02A770, 0x02A770u, 0x02CC68u);                           /* 0x02CC62 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02CC68 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02CC72u);                           /* 0x02CC6C jsr $2a8a2.l */
L_02CC72:
    goto L_02CC34;                                                   /* 0x02CC72 bra.b $2cc34 */
L_02CC74:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02CC74 swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                              /* 0x02CC76 move.w #$22, d0 */
    r->d[1] = r->d[0];                                               /* 0x02CC7A move.l d0, d1 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02CC80u);                           /* 0x02CC7C jsr $1ffa.w */
    r->d[0] &= 1u;                                                   /* 0x02CC80 andi.l #$1, d0 */
    r->d[0] |= r->d[1];                                              /* 0x02CC86 or.l d1, d0 */
    r->d[1] = 0x800054u;                                             /* 0x02CC88 move.l #$800054, d1 */
    CALL(Kk_02AA50, 0x02AA50u, 0x02CC94u);                           /* 0x02CC8E jsr $2aa50.l */
L_02CC94:
    r->pc = 0x02C068u; return 0;                                     /* 0x02CC94 bra.w $2c068 */
L_02CC98:
    r->d[0] = set_word(r->d[0], 0x1Du);                              /* 0x02CC98 move.w #$1d, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02CCA2u);                           /* 0x02CC9C jsr $2a96a.l */
L_02CCA2:
    r->pc = 0x02C068u; return 0;                                     /* 0x02CCA2 bra.w $2c068 */
L_02CCA6:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02CCA6 tst.l d6 ; 0x02CCA8 bpl.w $2c068 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) { r->pc = 0x02CE8Cu; return 0; } /* 0x02CCAC cmpi.w #$6, $5c(a3) ; 0x02CCB2 beq.w $2ce8c */
    r->pc = 0x02CCB6u; return 0;
}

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

int Kk_02CC12(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02CCB6u: goto L_02CCB6;   /* other entry of this span */
    case 0x02CCD6u: goto L_02CCD6;
    case 0x02CD0Eu: goto L_02CD0E;
    case 0x02CD1Eu: goto L_02CD1E;
    case 0x02CD52u: goto L_02CD52;
    case 0x02CD64u: goto L_02CD64;
    default: return entry_02CC12(m, r);
    }

L_02CCB6:
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x02D346u);  /* 0x02CCB6 cmpi.w #$b, $5c(a3); 0x02CCBC beq.w $2d346 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_02CCD8;          /* 0x02CCC0 tst.l $3c(a3); 0x02CCC4 bmi.b $2ccd8 */
    push_long(m, r, 0x02CCCCu);                                        /* 0x02CCC6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CCCC clr.w $58(a2) */
    push_long(m, r, 0x02CCD6u);                                        /* 0x02CCD0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02CCD6:
    return leave(r, 0x02CCA6u);                                        /* 0x02CCD6 bra.b $2cca6 */
L_02CCD8:
    if ((uint16_t)r->d[2] < 0x68u) goto L_02CD22;                      /* 0x02CCD8 cmpi.w #$68, d2; 0x02CCDC bcs.b $2cd22 */
L_02CCDE:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02C068u);             /* 0x02CCDE tst.l d6; 0x02CCE0 bpl.w $2c068 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x02CE8Cu);    /* 0x02CCE4 cmpi.w #$6, $5c(a3); 0x02CCEA beq.w $2ce8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x02D346u);  /* 0x02CCEE cmpi.w #$b, $5c(a3); 0x02CCF4 beq.w $2d346 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02CD10;                     /* 0x02CCF8 cmpi.w #$70, d2; 0x02CCFC bls.b $2cd10 */
L_02CCFE:
    push_long(m, r, 0x02CD04u);                                        /* 0x02CCFE jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CD04 clr.w $58(a2) */
    push_long(m, r, 0x02CD0Eu);                                        /* 0x02CD08 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02CD0E:
    goto L_02CCDE;                                                     /* 0x02CD0E bra.b $2ccde */
L_02CD10:
    if ((int16_t)r->d[3] > 0x54) goto L_02CCFE;                        /* 0x02CD10 cmpi.w #$54, d3; 0x02CD14 bgt.b $2ccfe */
    r->d[0] = 9u;                                                      /* 0x02CD16 moveq #$9, d0 */
    push_long(m, r, 0x02CD1Eu);                                        /* 0x02CD18 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02CD1E:
    return leave(r, 0x02C068u);                                        /* 0x02CD1E bra.w $2c068 */
L_02CD22:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02C068u);             /* 0x02CD22 tst.l d6; 0x02CD24 bpl.w $2c068 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x02CE8Cu);    /* 0x02CD28 cmpi.w #$6, $5c(a3); 0x02CD2E beq.w $2ce8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x02D346u);  /* 0x02CD32 cmpi.w #$b, $5c(a3); 0x02CD38 beq.w $2d346 */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_02CD54;                     /* 0x02CD3C cmpi.w #$48, d2; 0x02CD40 bls.b $2cd54 */
L_02CD42:
    push_long(m, r, 0x02CD48u);                                        /* 0x02CD42 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CD48 clr.w $58(a2) */
    push_long(m, r, 0x02CD52u);                                        /* 0x02CD4C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02CD52:
    goto L_02CD22;                                                     /* 0x02CD52 bra.b $2cd22 */
L_02CD54:
    if ((int16_t)r->d[3] > 0x58) goto L_02CD42;                        /* 0x02CD54 cmpi.w #$58, d3; 0x02CD58 bgt.b $2cd42 */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x02CD5A move.w #$e, d0 */
    push_long(m, r, 0x02CD64u);                                        /* 0x02CD5E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02CD64:
    return leave(r, 0x02C068u);                                        /* 0x02CD64 bra.w $2c068 */
}
