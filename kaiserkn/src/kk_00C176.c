/* ROM 0x00C176: screen "PUSH TEST SWITCH": wait for the test or a service switch, then print "WAIT A MOMENT". */
#include "kk_auto.h"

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

/* 0x00041A: clear the layers and load the default palette rows */
static int sub_00041A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x000488u;                                             /* 0x00041A lea.l $488(pc), a0 */
    r->a[1] = 0x624000u;                                             /* 0x00041E movea.l #$624000, a1 */
    r->d[3] = 7u;                                                    /* 0x000424 moveq #$7, d3 */
    r->d[0] = 2u;                                                    /* 0x000426 moveq #$2, d0 */
    if (rd8(m, r->a[5] - 0x7EFAu) != 0u) goto L_000430;              /* 0x000428 tst.b -$7efa(a5) ; 0x00042C bne.b $430 */
    r->d[0] = 0x3Eu;                                                 /* 0x00042E moveq #$3e, d0 */
L_000430:
    r->a[1] += r->d[0];                                              /* 0x000430 adda.l d0, a1 */
    wr16(m, r->a[5] - 0x7EF8u, (uint16_t)r->d[0]);                   /* 0x000432 move.w d0, -$7ef8(a5) */
L_000436:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x000436 move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x00043Au);                           /* 0x000438 bsr.b $478.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x00043A move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x00043Eu);                           /* 0x00043C bsr.b $478.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x00043E move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x000442u);                           /* 0x000440 bsr.b $478.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x000442 move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x000446u);                           /* 0x000444 bsr.b $478.l */
    r->a[1] = r->a[1] + 0x800u;                                      /* 0x000446 lea.l $800(a1), a1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));           /* 0x00044A dbra d3, $436 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_000436;
    r->a[1] = 0x620000u;                                             /* 0x00044E movea.l #$620000, a1 */
    r->d[3] = 7u;                                                    /* 0x000454 moveq #$7, d3 */
    r->d[0] = set_word(r->d[0], 0x100Fu);                            /* 0x000456 move.w #$100f, d0 */
L_00045A:
    r->d[1] = set_word(r->d[1], 0xFFu);                              /* 0x00045A move.w #$ff, d1 */
L_00045E:
    wr16(m, r->a[1], (uint16_t)r->d[0]);                             /* 0x00045E move.w d0, (a1)+ */
    r->a[1] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x000460 dbra d1, $45e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00045E;
    r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28);                      /* 0x000464 ror.l #$4, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x400u));       /* 0x000466 addi.w #$400, d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));           /* 0x00046A dbra d3, $45a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_00045A;
    wr16(m, 0x626000u, 0x800u);                                      /* 0x00046E move.w #$800, $626000.l */
    r->pc = rd32(m, r->a[7]);                                        /* 0x000476 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x001FD2: clear D1 text lines of D0 columns that end at A0, from the bottom up */
static int sub_001FD2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[7]);                              /* 0x001FD2 move.w d7, -(a7) */
    r->d[7] = set_word(r->d[7], 0u);                                 /* 0x001FD4 clr.w d7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001FD6 subq.w #$1, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FD8 subq.w #$1, d1 */
L_001FDA:
    push_long(m, r, r->a[0]);                                        /* 0x001FDA move.l a0, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x001FDC move.w d0, -(a7) */
L_001FDE:
    r->a[0] -= 2u;                                                   /* 0x001FDE move.w d7, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[7]);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001FE0 dbra d0, $1fde */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_001FDE;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                   /* 0x001FE4 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x001FE6 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[0] = r->a[0] - 0x80u;                                       /* 0x001FE8 lea.l -$80(a0), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FEC dbra d1, $1fda */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_001FDA;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                   /* 0x001FF0 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x001FF2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00C176(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sw;

    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00C1B4u: goto L_00C1B4;          /* turn of the wait loop, or its end */
    case 0x00C1CEu: goto L_00C1CE;          /* turn of the wait loop, or its end */
    default: break;
    }
    CALL(Kk_0007E0, 0x0007E0u, 0x00C17Cu);                           /* 0x00C176 jsr $7e0.l */
    CALL(sub_00041A, 0x00041Au, 0x00C182u);                           /* 0x00C17C jsr $41a.l */
    CALL(Kk_000380, 0x000380u, 0x00C188u);                           /* 0x00C182 jsr $380.l */
    CALL(Kk_00032E, 0x00032Eu, 0x00C18Eu);                           /* 0x00C188 jsr $32e.l */
    CALL(Kk_000364, 0x000364u, 0x00C194u);                           /* 0x00C18E jsr $364.l */
    r->d[6] = set_word(r->d[6], 0x8F00u);                            /* 0x00C194 move.w #$8f00, d6 */
    r->a[0] = 0x61C638u;                                             /* 0x00C198 lea.l $61c638.l, a0 */
    print_text(m, r, 0x00C1A2u);                              /* DATA 0x00C1A2-0x00C1B3: inline text "PUSH TEST SWITCH" read by 0x0022B2 */ /* 0x00C19E jsr $22b2.w */
    r->pc = 0x00C1B4u; return 0;                                     /* one turn of the wait loop per call */
L_00C1B4:
    sw = rd16(m, 0x4A0000u);                                         /* a write there kicks the watchdog, it does not change the switches */
    wr16(m, 0x4A0000u, (uint16_t)r->d[0]);                           /* 0x00C1B4 move.w d0, $4a0000.l */
    if ((sw & 2u) == 0u) goto L_00C1CE;               /* 0x00C1BA btst.b #$1, $4a0001.l ; 0x00C1C2 beq.b $c1ce */
    if ((sw & 0x800u) != 0u) { r->pc = 0x00C1B4u; return 0; }               /* 0x00C1C4 btst.b #$3, $4a0000.l ; 0x00C1CC bne.b $c1b4 */
L_00C1CE:
    CALL(Kk_0025F2, 0x0025F2u, 0x00C1D4u);                           /* 0x00C1CE jsr $25f2.l */
    r->a[0] = 0x61C7B6u;                                             /* 0x00C1D4 lea.l $61c7b6.l, a0 */
    print_text(m, r, 0x00C1DEu);                              /* DATA 0x00C1DE-0x00C1EB: inline text "WAIT A MOMENT" read by 0x0022B2 */ /* 0x00C1DA jsr $22b2.w */
    wr8(m, r->a[5] + 0x314Au, 0xFFu);                                /* 0x00C1EC st.b $314a(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00C1F0 rts */
    r->a[7] += 4u;
    return 0;
}
