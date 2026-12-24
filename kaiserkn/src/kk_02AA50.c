/* ROM 0x02AA50: save D0.w and D1.l, swap D0, store new D0.w to A2+0x58 via 0x02AA22, set D1=7, and yield 1 frame at 0x000A86 via 0x02A8A2. */
#include "kk_auto.h"
int Kk_02AA22(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02AA50(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02AA96u: goto L_02AA96;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AA5Au: goto L_02AA5A;
    case 0x02AA62u: goto L_02AA62;
    default: break;
    }
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x02AA50 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                        /* 0x02AA52 move.l d1, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02AA54 swap d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02AA5Au);                           /* 0x02AA56 jsr $2aa22(pc) */
L_02AA5A:
    if (r->d[0] == 0u) goto L_02A4EE;                                /* 0x02AA5A beq.w $2a4ee */
L_02AA5E:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AA62u);                           /* 0x02AA5E jsr $2a8a2(pc) */
L_02AA62:
    if (rd16(m, r->a[2] + 0x5Au) == 0x47u) goto L_02AA5E;            /* 0x02AA62 cmpi.w #$47, $5a(a2) ; 0x02AA68 beq.b $2aa5e */
    if ((r->d[7] & 0x80000000u) == 0u) goto L_02A4EE;                /* 0x02AA6A btst.b #$1f, d7 ; 0x02AA6E beq.w $2a4ee */
    if ((r->d[7] & 4u) == 0u) goto L_02AA5E;                         /* 0x02AA72 btst.b #$2, d7 ; 0x02AA76 beq.b $2aa5e */
    if ((r->d[6] & 0x80000000u) != 0u) goto L_02AA84;                /* 0x02AA78 btst.b #$1f, d6 ; 0x02AA7C bne.b $2aa84 */
    if ((int16_t)rd16(m, r->a[2] + 0x3Cu) >= 0) goto L_02AA5E;       /* 0x02AA7E tst.w $3c(a2) ; 0x02AA82 bpl.b $2aa5e */
L_02AA84:
    if ((uint16_t)r->d[2] > rd16(m, r->a[7])) goto L_02AA5E;         /* 0x02AA84 cmp.w (a7), d2 ; 0x02AA86 bhi.b $2aa5e */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 2u));              /* 0x02AA88 move.w $2(a7), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                  /* 0x02AA8C move.w d3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[0]));      /* 0x02AA8E add.w d0, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02AA90 add.w d0, d0 */
    if ((uint16_t)r->d[1] > (uint16_t)r->d[0]) goto L_02AA5E;        /* 0x02AA92 cmp.w d0, d1 ; 0x02AA94 bhi.b $2aa5e */
L_02AA96:
    r->a[7] += 4u;                                                   /* 0x02AA96 addq.l #$4, a7 */
    if ((r->d[6] & 0x80000000u) == 0u) goto L_02AAB2;                /* 0x02AA98 btst.b #$1f, d6 ; 0x02AA9C beq.b $2aab2 */
    r->d[0] = set_byte(r->d[0], 8u);                                 /* 0x02AA9E move.b #$8, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_02AAAC;          /* 0x02AAA2 btst.b #$0, $c(a2) ; 0x02AAA8 bne.b $2aaac */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] - 4u));            /* 0x02AAAA subq.b #$4, d0 */
L_02AAAC:
    r->d[0] = set_byte(r->d[0], (uint8_t)~r->d[0]);                  /* 0x02AAAC not.b d0 */
    wr8(m, r->a[2] + 0x67u, (uint8_t)r->d[0]);                       /* 0x02AAAE move.b d0, $67(a2) */
L_02AAB2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                   /* 0x02AAB2 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->pc = 0x02A9E0u; return 0;                                     /* 0x02AAB4 bra.w $2a9e0 */
L_02A4EE:
    r->a[7] += 6u;                                                   /* 0x02A4EE addq.l #$6, a7 */
    r->d[0] = 0u;                                                    /* 0x02A4F0 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A4F2 rts */
    r->a[7] += 4u;
    return 0;
}
