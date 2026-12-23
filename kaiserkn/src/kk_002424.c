/* ROM 0x002424: debug display: free memory gauge D0, then the state of the 48 tasks at 0x408162 (wait count, W = waiting, E = with an end handler, ---- = free). */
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

/* 0x0022F8: print the low byte of D0 as 3 decimal digits before A0 */
static int sub_0022F8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);                                        /* 0x0022F8 movem.l d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    r->d[4] = r->d[0];                                               /* 0x0022FC move.l d0, d4 */
    r->d[4] &= 0xFFu;                                                /* 0x0022FE andi.l #$ff, d4 */
    r->d[5] = set_word(r->d[5], 0x20u);                              /* 0x002304 move.w #$20, d5 */
    r->pc = 0x00232Cu; return Kk_00232C(m, r);                       /* 0x002308 bra.b $232c */
}

int Kk_002424(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61CBA0u;                                             /* 0x002424 lea.l $61cba0.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8700u);                            /* 0x00242A move.w #$8700, d6 */
    r->d[1] = 0xCu;                                                  /* 0x00242E moveq #$c, d1 */
    CALL(Kk_0024B8, 0x0024B8u, 0x002434u);                           /* 0x002430 jsr $24b8(pc) */
    if (rd8(m, 0x40E1CFu) == 0u) goto L_0024B6;                      /* 0x002434 nop ; 0x002436 tst.b $40e1cf.l ; 0x00243C beq.b $24b6 */
    r->a[0] = 0x61C842u;                                             /* 0x00243E lea.l $61c842.l, a0 */
    r->a[6] = 0x408162u;                                             /* 0x002444 lea.l $408162.l, a6 */
    r->d[2] = set_word(r->d[2], 0x2Fu);                              /* 0x00244A move.w #$2f, d2 */
    r->d[3] = set_word(r->d[3], 9u);                                 /* 0x00244E move.w #$9, d3 */
L_002452:
    push_long(m, r, r->a[0]);                                        /* 0x002452 move.l a0, -(a7) */
    if (rd16(m, r->a[6]) == 0u) goto L_00248E;                       /* 0x002454 tst.w (a6) ; 0x002456 beq.b $248e */
    if ((int16_t)rd16(m, r->a[6]) >= 0) goto L_002462;               /* 0x002458 bpl.b $2462 */
    print_text(m, r, 0x00245Eu);                              /* DATA 0x00245E-0x00245F: inline text " " read by 0x0022B2 */ /* 0x00245A jsr $22b2.w */
    goto L_00246C;                                                   /* 0x002460 bra.b $246c */
L_002462:
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x002462 move.w #$8500, d6 */
    print_text(m, r, 0x00246Au);                              /* DATA 0x00246A-0x00246B: inline text "W" read by 0x0022B2 */ /* 0x002466 jsr $22b2.w */
L_00246C:
    r->d[6] = set_word(r->d[6], 0x8700u);                            /* 0x00246C move.w #$8700, d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 6u));              /* 0x002470 move.w $6(a6), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00247Au);                           /* 0x002474 jsr $22f8.l */
    if (rd32(m, r->a[6] + 8u) == 0u) goto L_00249C;                  /* 0x00247A tst.l $8(a6) ; 0x00247E beq.b $249c */
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x002480 move.w #$8500, d6 */
    r->d[6] = set_byte(r->d[6], 0x45u);                              /* 0x002484 move.b #$45, d6 */
    wr16(m, r->a[0] + 4u, (uint16_t)r->d[6]);                        /* 0x002488 move.w d6, $4(a0) */
    goto L_00249C;                                                   /* 0x00248C bra.b $249c */
L_00248E:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x00248E move.w #$8300, d6 */
    print_text(m, r, 0x002496u);                              /* DATA 0x002496-0x00249B: inline text "----" read by 0x0022B2 */ /* 0x002492 jsr $22b2.w */
L_00249C:
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x00249C movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[0] = r->a[0] - 0x80u;                                       /* 0x00249E lea.l -$80(a0), a0 */
    r->a[6] = r->a[6] + 0x200u;                                      /* 0x0024A2 lea.l $200(a6), a6 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));           /* 0x0024A6 dbra d3, $24b2 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_0024B2;
    r->a[0] = r->a[0] + 0x4F6u;                                      /* 0x0024AA lea.l $4f6(a0), a0 */
    r->d[3] = set_word(r->d[3], 9u);                                 /* 0x0024AE move.w #$9, d3 */
L_0024B2:
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));           /* 0x0024B2 dbra d2, $2452 */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_002452;
L_0024B6:
    r->pc = rd32(m, r->a[7]);                                        /* 0x0024B6 rts */
    r->a[7] += 4u;
    return 0;
}
