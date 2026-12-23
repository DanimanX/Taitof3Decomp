/* ROM 0x004120: boot task start (task table 0x000FF6): reset video/sprite
 * state (0x2640, 0x26BA), poll the inputs (0x1372), handle a held service
 * button (0xA43E), set the 0x13C9/0x13CA flags, clear 0x30C2, set 0x30C3 when
 * the input pairs 0x138B/0x138D read 0x7E/0x7D, and print "WAIT A MOMENT" on
 * the text layer at 0x61C7B6 (inline string after jsr 0x22B2); execution then
 * continues at 0x00416E (separate routine), which is where this draft stops.
 *
 * inj.py 004120 P_play2500 000276 N=12 F3_EXIT=00416E F3_INJECT_ABORT=1 F3_PORTS=1 F3_NOIRQ=1
 * (the task never returns: the pair ends at 0x00416E with SP = entry SP). */
#include "kk_auto.h"

/* ROM 0x00A43E: clear $1396(A5); unless $314A(A5) is set, play the jingle for a
 * held test/service/tilt bit of port 0x4A0002 (bits 1..3 active low). */
static int sub_a43e(const f3mem_t *m, f3regs_t *r)
{
    uint8_t p;

    wr16(m, r->a[5] + 0x1396u, 0u);                               /* 0x00A43E clr.w $1396(a5) */
    if (rd8(m, r->a[5] + 0x314Au) != 0u) {                        /* 0x00A442 tst.b $314a(a5) ; bne.b $a43c */
        r->a[7] += 4u;                                            /* 0x00A43C rts */
        return 0;
    }
    p = rd8(m, 0x4A0002u);                                        /* 0x00A448 move.b $4a0002.l,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | p;
    if ((p & 0x0Eu) == 0x0Eu) {                                   /* 0x00A44E..0x00A45E btst #1/#2/#3,d0 ; 0x00A460 bra $a43c */
        r->a[7] += 4u;                                            /* 0x00A43C rts */
        return 0;
    }
    r->pc = 0x00A44Eu;                                            /* held: alarm, wait (0x000A86) and restart, never back here */
    return Kk_00A43E(m, r);
}

/* ROM 0x0022B2: print the NUL-terminated string that follows the jsr, as words
 * D6.w (attribute high byte, char low byte) written downwards at -(A0); return
 * past the string (word aligned). */
static void print_22b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                               /* 0x0022B2 movea.l (a7),a1 */
    uint32_t t;
    uint8_t c;

    for (;;) {
        c = rd8(m, a1); a1++;                                     /* 0x0022B4 move.b (a1)+,d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | c;
        if (c == 0u) break;                                       /* 0x0022B6 beq.b $22bc */
        r->a[0] -= 2u;                                            /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }                                                             /* 0x0022BA bra.b $22b4 */
    t = r->d[6]; r->d[6] = a1; a1 = t;                            /* 0x0022BC exg d6,a1 */
    r->d[6] += 1u;                                                /* 0x0022BE addq.l #1,d6 */
    r->d[6] &= ~1u;                                               /* 0x0022C0 bclr #0,d6 */
    wr32(m, r->a[7], r->d[6]);                                    /* 0x0022C4 move.l d6,(a7) */
    t = r->d[6]; r->d[6] = a1; r->a[1] = t;                       /* 0x0022C6 exg d6,a1 */
    r->a[7] += 4u;                                                /* 0x0022C8 rts */
}

int Kk_004120(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, 0x00004124u);                                 /* 0x004120 jsr $2640.w */
    if (Kk_002640(m, r) < 0) return -1;
    push_long(m, r, 0x00004128u);                                 /* 0x004124 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x0000412Cu);                                 /* 0x004128 jsr $1372.w */
    if (Kk_001372(m, r) < 0) return -1;
    push_long(m, r, 0x00004132u);                                 /* 0x00412C jsr $a43e.l */
    if (sub_a43e(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                             /* yielded with the switch held */

    wr8(m, a5 + 0x13C9u, 0xFFu);                                  /* 0x004132 st.b $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                  /* 0x004136 st.b $13ca(a5) */
    wr16(m, a5 + 0x30C2u, 0u);                                    /* 0x00413A clr.w $30c2(a5) */
    if (rd8(m, a5 + 0x138Bu) == 0x7Eu &&                          /* 0x00413E cmpi.b #$7e,$138b(a5) ; 0x004144 bne */
        rd8(m, a5 + 0x138Du) == 0x7Du)                            /* 0x004146 cmpi.b #$7d,$138d(a5) ; 0x00414C bne */
        wr8(m, a5 + 0x30C3u, 0xFFu);                              /* 0x00414E st.b $30c3(a5) */

    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8300u;                  /* 0x004152 move.w #$8300,d6 */
    r->a[0] = 0x0061C7B6u;                                        /* 0x004156 lea $61c7b6.l,a0 */
    push_long(m, r, 0x00004160u);                                 /* 0x00415C jsr $22b2.w ("WAIT A MOMENT" at 0x004160) */
    print_22b2(m, r);
    r->pc = 0x00416Eu;
    return 0;                                                     /* falls into 0x00416E (F3_EXIT) */
}
