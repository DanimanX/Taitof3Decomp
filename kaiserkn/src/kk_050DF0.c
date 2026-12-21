/* ROM 0x050DF0: debug map selector: each frame print "MAP?=" and D7 at 0x61C82E, step D7 through 0..11 with up/down, and return the choice in D0 when button 1 is pressed (task body, yields with jsr $A86) */
#include "kk_auto.h"

/* ROM 0x0022B2: print the inline NUL-terminated string at the return address backwards into -(A0)
 * with attribute D6[15:8]; the return address moves past the (even-aligned) string. */
static void s_print_inline(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                                 /* 0x0022B4 move.b (a1)+,d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        if (ch == 0u) break;                                       /* 0x0022B6 beq.b $22bc */
        r->a[0] -= 2u;                                             /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->a[1] = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C6 exg ; addq.l #1 ; bclr #0 ; exg */
    wr32(m, r->a[7], r->a[1]);                                     /* 0x0022C4 move.l d6,(a7) */
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* One half of 0x04534A: pack the current/previous input bytes; when nothing changed, report no
 * press until the auto-repeat counter at `cnt` runs out; the result is active high. */
static uint16_t s_input_half(const f3mem_t *m, uint32_t cnt, uint16_t cur, uint16_t prev)
{
    if (prev == cur) {
        uint16_t c = (uint16_t)(rd16(m, cnt) - 1u);
        wr16(m, cnt, c);                                           /* subq.w #1,cnt */
        if ((c & 0x8000u) == 0u) cur = 0xFFFFu;                    /* bmi skips move.w #$ffff,d0 */
    } else {
        wr16(m, cnt, 0x000Cu);
    }
    return (uint16_t)~cur;
}

/* ROM 0x04534A: newly pressed (or auto-repeating) inputs: D0 = P2:P1 halves, active high. */
static void s_read_inputs(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cur, prev, lo, hi;

    push_word(m, r, (uint16_t)r->d[1]);                            /* 0x04534A moveq #0,d0 ; 0x04534C move.w d1,-(a7) */
    cur = (uint16_t)((rd8(m, a5 + 0x138Fu) << 8) | rd8(m, a5 + 0x138Bu));  /* 0x04534E..0x04535A */
    prev = (uint16_t)((rd8(m, a5 + 0x138Eu) << 8) | rd8(m, a5 + 0x138Au)); /* 0x045352..0x04535E */
    lo = s_input_half(m, a5 + 0x45D2u, cur, prev);                 /* 0x045362..0x045378 */
    cur = (uint16_t)((rd8(m, a5 + 0x1391u) << 8) | rd8(m, a5 + 0x138Du));  /* 0x04537A..0x045388 */
    prev = (uint16_t)((rd8(m, a5 + 0x1390u) << 8) | rd8(m, a5 + 0x138Cu)); /* 0x045380..0x04538C */
    hi = s_input_half(m, a5 + 0x45D4u, cur, prev);                 /* 0x045390..0x0453A6 */
    r->d[0] = ((uint32_t)hi << 16) | lo;                           /* 0x0453A8 swap d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7]));                 /* 0x0453AA move.w (a7)+,d1 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                 /* 0x0453AC rts */
}

int Kk_050DF0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x050DF0u: goto L_050DF0;
    case 0x050DFCu: goto L_050DFC;
    default: return -1;
    }

L_050DF0:
    push_long(m, r, r->d[7]);                                      /* 0x050DF0 move.l d7,-(a7) */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                /* 0x050DF2 move.w d0,d7 */
L_050DF4:
    push_word(m, r, 1u);                                           /* 0x050DF4 move.w #1,-(a7) */
    push_long(m, r, 0x00050DFCu);                                  /* 0x050DF8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_050DFC:
    r->a[7] += 2u;                                                 /* 0x050DFC addq.l #2,a7 */
    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x050DFE move.w #$8500,d6 */
    r->a[0] = 0x0061C82Eu;                                         /* 0x050E02 lea $61c82e.l,a0 */
    push_long(m, r, 0x00050E0Cu);                                  /* 0x050E08 jsr $22b2.w ; 0x050E0C "MAP?=",0 */
    s_print_inline(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                /* 0x050E12 move.w d7,d0 */
    push_long(m, r, 0x00050E18u);                                  /* 0x050E14 jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;
    push_long(m, r, 0x00050E1Eu);                                  /* 0x050E18 jsr $4534a.l */
    s_read_inputs(m, r);

    if (r->d[0] & 0x01u) {                                         /* 0x050E1E btst #0,d0 ; 0x050E22 beq $50e30 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));     /* 0x050E24 addq.w #1,d7 */
        if ((uint16_t)r->d[7] > 0x000Bu)                           /* 0x050E26 cmpi.w #$b,d7 ; 0x050E2A bls $50df4 */
            r->d[7] = 0u;                                          /* 0x050E2C moveq #0,d7 ; 0x050E2E bra $50df4 */
        goto L_050DF4;
    }
    if (r->d[0] & 0x02u) {                                         /* 0x050E30 btst #1,d0 ; 0x050E34 beq $50e3e */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));     /* 0x050E36 subq.w #1,d7 */
        if ((uint16_t)r->d[7] & 0x8000u)                           /* 0x050E38 bpl $50df4 */
            r->d[7] = 0x0Bu;                                       /* 0x050E3A moveq #$b,d7 ; 0x050E3C bra $50df4 */
        goto L_050DF4;
    }
    if ((r->d[0] & 0x10u) == 0u) goto L_050DF4;                    /* 0x050E3E btst #4,d0 ; 0x050E42 beq $50df4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                /* 0x050E44 move.w d7,d0 */
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x050E46 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                      /* 0x050E48 rts */
    r->a[7] += 4u;
    return 0;
}
