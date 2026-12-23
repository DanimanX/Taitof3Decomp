/* ROM 0x007F16: sound test: volume line (Z = selected): plays the test sound 0x201 and shows the value A5+0x315A as a gauge. */
#include "kk_auto.h"
int Kk_007F98(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_007F16(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x007F2Eu: goto L_007F2E;          /* resumed after a call */
    case 0x007F3Au: goto L_007F3A;          /* resumed after a call */
    default: break;
    }
    r->a[1] = r->a[5] + 0x315Au;                                     /* 0x007F16 lea.l $315a(a5), a1 */
    if ((r->sr & 4u) == 0u) goto L_007F56;                           /* 0x007F1A bne.b $7f56 */
    if (rd16(m, r->a[5] + 0x27DCu) == 0x201u) goto L_007F42;         /* 0x007F1C cmpi.w #$201, $27dc(a5) ; 0x007F22 beq.b $7f42 */
    push_word(m, r, rd16(m, r->a[5] + 0x27DCu));                     /* 0x007F24 move.w $27dc(a5), -(a7) */
    push_long(m, r, 0x007F2Eu);                                      /* 0x007F28 jsr $96ed4.l */
    r->pc = 0x096ED4u;
    return 0;
L_007F2E:
    r->a[7] += 2u;                                                   /* 0x007F2E addq.l #$2, a7 */
    push_word(m, r, 0x201u);                                         /* 0x007F30 move.w #$201, -(a7) */
    push_long(m, r, 0x007F3Au);                                      /* 0x007F34 jsr $96d1a.l */
    r->pc = 0x096D1Au;
    return 0;
L_007F3A:
    r->a[7] += 2u;                                                   /* 0x007F3A addq.l #$2, a7 */
    wr16(m, r->a[5] + 0x27DCu, 0x201u);                              /* 0x007F3C move.w #$201, $27dc(a5) */
L_007F42:
    CALL(Kk_0093AC, 0x0093ACu, 0x007F46u);                           /* 0x007F42 jsr $93ac(pc) */
    if ((r->d[0] & 4u) == 0u) goto L_007F8A;                         /* 0x007F46 btst.b #$2, d0 ; 0x007F4A beq.b $7f8a */
    if ((r->d[0] & 8u) == 0u) goto L_007F7E;                         /* 0x007F4C btst.b #$3, d0 ; 0x007F50 beq.b $7f7e */
    CALL(Kk_007F98, 0x007F98u, 0x007F56u);                           /* 0x007F52 bsr.w $7f98.l */
L_007F56:
    wr8(m, r->a[1], rd8(m, r->a[1]) & 0x3Fu);                        /* 0x007F56 andi.b #$3f, (a1) */
    r->d[0] = 0u;                                                    /* 0x007F5A moveq #$0, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[1])));         /* 0x007F5C move.b (a1), d0 */
    r->d[1] = 7u;                                                    /* 0x007F5E moveq #$7, d1 */
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x007F60 move.w #$8500, d6 */
    r->a[1] = r->a[0];                                               /* 0x007F64 movea.l a0, a1 */
    CALL(Kk_0024B8, 0x0024B8u, 0x007F6Cu);                           /* 0x007F66 jsr $24b8.l */
    r->a[0] = r->a[1] - 0x10u;                                       /* 0x007F6C lea.l -$10(a1), a0 */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x007F70 move.w #$8300, d6 */
    print_text(m, r, 0x007F78u);                              /* DATA 0x007F78-0x007F7B: inline text "MAX" read by 0x0022B2 */ /* 0x007F74 jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007F7C rts */
    r->a[7] += 4u;
    return 0;
L_007F7E:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[1])));         /* 0x007F7E move.b (a1), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] + 1u));            /* 0x007F80 addq.b #$1, d1 */
    if ((uint8_t)r->d[1] < 0x40u) goto L_007F90;                     /* 0x007F82 cmpi.b #$40, d1 ; 0x007F86 bcs.b $7f90 */
    goto L_007F92;                                                   /* 0x007F88 bra.b $7f92 */
L_007F8A:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[1])));         /* 0x007F8A move.b (a1), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] - 1u));            /* 0x007F8C subq.b #$1, d1 */
    if ((uint8_t)r->d[1] > 0xFFu - 1u) goto L_007F92;                /* 0x007F8E bcs.b $7f92 */
L_007F90:
    wr8(m, r->a[1], (uint8_t)r->d[1]);                               /* 0x007F90 move.b d1, (a1) */
L_007F92:
    CALL(Kk_007F98, 0x007F98u, 0x007F94u);                           /* 0x007F92 bsr.b $7f98.l */
    goto L_007F56;                                                   /* 0x007F94 bra.w $7f56 */
}
