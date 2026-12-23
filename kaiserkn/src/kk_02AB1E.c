/* ROM 0x02AB1E: task segment; clear word A2+0x58, copy D0.w to D1.w, and enter 0x02A8A2 which yields 1 frame via jsr $A86. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* per-fighter AI callbacks: A2+0x100 holds the range check that each fighter's AI stored there (move.l #x, $100(a2)) */
static int callback(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    r->pc = fn;
    switch (fn) {
    case 0x02A516u: r->d[0] = 0xFFFFFFFFu; r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u); r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0; /* 0x02A516 moveq #-1,d0 */
    case 0x02A518u: r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;   /* 0x02A518 rts */
    case 0x02B3E6u: return Kk_02B3E6(m, r);
    case 0x02B3A0u: return Kk_02B3A0(m, r);
    case 0x02C5EEu: return Kk_02C5EE(m, r);
    case 0x02DAD0u: return Kk_02DAD0(m, r);
    case 0x02EF0Cu: return Kk_02EF0C(m, r);
    case 0x030326u: return Kk_030326(m, r);
    case 0x03107Au: return Kk_03107A(m, r);
    case 0x033896u: return Kk_033896(m, r);
    case 0x036D42u: return Kk_036D42(m, r);
    case 0x038128u: return Kk_038128(m, r);
    case 0x039304u: return Kk_039304(m, r);
    case 0x03A7F6u: return Kk_03A7F6(m, r);
    case 0x03A9A0u: return Kk_03A9A0(m, r);
    case 0x03BBC8u: return Kk_03BBC8(m, r);
    default: return -1;             /* the ROM stores no other value there */
    }
}

int Kk_02AB1E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AB26u: goto L_02AB26;          /* entered by a branch from another fragment */
    case 0x02AB30u: goto L_02AB30;          /* entered by a branch from another fragment */
    case 0x02AB4Eu: goto L_02AB4E;
    case 0x02AB60u: goto L_02AB60;
    default: break;
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02AB1E move.w #$0, $58(a2) */
    goto L_02AB48;                                                   /* 0x02AB24 bra.b $2ab48 */
L_02AB26:
    wr16(m, r->a[2] + 0x58u, 3u);                                    /* 0x02AB26 move.w #$3, $58(a2) */
    goto L_02AB36;                                                   /* 0x02AB2C bra.w $2ab36 */
L_02AB30:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02AB30 move.w #$0, $58(a2) */
L_02AB36:
    r->d[1] = r->d[0];                                               /* 0x02AB36 move.l d0, d1 */
    r->d[0] = 0u;                                                    /* 0x02AB38 moveq #$0, d0 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02AB3Eu);                           /* 0x02AB3A jsr $1ffa.w */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                     /* 0x02AB3E swap d1 */
    r->d[0] = (uint16_t)r->d[0] * (uint16_t)r->d[1];                 /* 0x02AB40 mulu.w d1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02AB42 swap d0 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                     /* 0x02AB44 swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[1]));      /* 0x02AB46 add.w d1, d0 */
L_02AB48:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x02AB48 move.w d0, d1 */
L_02AB4A:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AB4Eu);                           /* 0x02AB4A jsr $2a8a2(pc) */
L_02AB4E:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x02AB4E subq.w #$1, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_02A516;                      /* 0x02AB50 beq.w $2a516 */
    if ((int16_t)r->d[2] < 0) goto L_02A500;                         /* 0x02AB54 tst.w d2 ; 0x02AB56 bmi.w $2a500 */
    push_long(m, r, 0x02AB60u);                                      /* 0x02AB5A jsr ([$100, a2]) */
    if (callback(m, r, rd32(m, r->a[2] + 0x100u)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                                /* the callback waits: the task goes on inside it */
    if (r->pc == 0x03A9A4u) return 0;                                /* 0x03A7F6 does not come back: its dispatcher 0x03A9A4 goes on */
L_02AB60:
    if (r->d[0] == 0u) goto L_02A500;                                /* 0x02AB60 beq.w $2a500 */
    goto L_02AB4A;                                                   /* 0x02AB64 bra.b $2ab4a */
L_02A500:
    r->d[0] = 0u;                                                    /* 0x02A500 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A502 rts */
    r->a[7] += 4u;
    return 0;
L_02A516:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A516 moveq #$ff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A518 rts */
    r->a[7] += 4u;
    return 0;
}
