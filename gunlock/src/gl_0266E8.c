/* ROM 0x0266E8: reset player 1/2 text banner area and start the countdown sequence */
#include "gl_auto.h"

/* 0x002922 (no capture reaches it on its own): clear D0 rows of D1 words at
 * A0+2 with stride 0x80. */
static void sub_002922(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t n1, n0;

    push_word(m, r, (uint16_t)r->d[7]);            /* 0x002922 move.w d7,-(a7) */
    r->d[7] &= 0xFFFF0000u;                        /* 0x002924 clr.w d7 */
    n1 = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);     /* 0x002926 subq.w #1,d1 */
    r->d[1] = set_word(r->d[1], n1);
    n0 = (uint16_t)((r->d[0] & 0xFFFFu) - 1u);     /* 0x002928 subq.w #1,d0 */
    r->d[0] = set_word(r->d[0], n0);
    a0 += 2u;                                      /* 0x00292A addq.l #2,a0 */

    for (;;) {
        uint16_t c = n1;
        push_long(m, r, a0);                       /* 0x00292C move.l a0,-(a7) */
        push_word(m, r, n1);                       /* 0x00292E move.w d1,-(a7) */
        for (;;) {
            a0 -= 2u;
            wr16(m, a0, (uint16_t)r->d[7]);        /* 0x002930 move.w d7,-(a0) */
            c = (uint16_t)(c - 1u);                /* 0x002932 dbra d1 */
            if (c == 0xFFFFu) {
                break;
            }
        }
        r->d[1] = set_word(r->d[1], rd16(m, r->a[7])); /* 0x002936 move.w (a7)+,d1 */
        r->a[7] += 2u;
        a0 = rd32(m, r->a[7]);                     /* 0x002938 movea.l (a7)+,a0 */
        r->a[7] += 4u;
        a0 += 0x80u;                               /* 0x00293A lea $80(a0),a0 */
        r->d[0] = set_word(r->d[0], n0);
        n0 = (uint16_t)(n0 - 1u);                  /* 0x00293E dbra d0 */
        if (n0 == 0xFFFFu) {
            break;
        }
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7])); /* 0x002942 move.w (a7)+,d7 */
    r->a[7] += 2u;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x002944 rts */
}

/* 0x001D72 (no capture reaches it yet, not counted) */
static void sub_001D72(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t str)
{
    uint32_t a1 = str;

    for (;;) {
        uint8_t c = rd8(m, a1);
        a1 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
        if (c == 0u) {
            break;
        }
        wr16(m, a0, (uint16_t)r->d[1]);
        a0 += 0x80u;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;
}

int Gl_0266E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd16(m, a4) != 0u) {                       /* 0x0266E8 tst.w (a4) ; bne $26704 */
        /* 0x026704..0x026716 (no capture reaches it yet, not counted) */
        a0 = 0x0061C882u;
        wr16(m, a0 - 0x80u, 0u);
        wr16(m, a0 - 0x82u, 0u);
        r->d[0] = 5u;
        r->d[1] = 1u;
        push_long(m, r, 0x0002671Au);
        sub_002922(m, r, a0);
    } else {
        a0 = 0x0061C202u;                          /* 0x0266EC lea $61c202,a0 */
        wr16(m, a0 + 0x380u, 0u);                  /* 0x0266F2 clr.w $380(a0) */
        wr16(m, a0 + 0x37Eu, 0u);                  /* 0x0266F6 clr.w $37e(a0) */
        r->d[0] = 5u;                              /* 0x0266FA moveq #$5,d0 */
        r->d[1] = 1u;                              /* 0x0266FC moveq #$1,d1 */
        push_long(m, r, 0x00026702u);              /* 0x0266FE jsr $2922.w */
        sub_002922(m, r, a0);
    }

    wr8(m, a4 + 0x00C8u, 8u);                      /* 0x02671A move.b #$8,$c8(a4) */
    wr8(m, a4 + 0x00CAu, 0xFFu);                   /* 0x026720 move.b #$ff,$ca(a4) */
    wr8(m, a4 + 0x00CFu, 0u);                      /* 0x026726 clr.b $cf(a4) */

    for (;;) {
        uint8_t c8 = (uint8_t)(rd8(m, a4 + 0x00C8u) - 1u); /* 0x02672A subq.b #1,$c8(a4) */
        wr8(m, a4 + 0x00C8u, c8);
        if ((int8_t)c8 < 0) {                      /* 0x02672E bmi.w $26220 */
            /* 0x026220 (no capture reaches it yet, not counted) */
            return Gl_026220(m, r);
        }

        push_long(m, r, 0x00026736u);              /* 0x026732 jsr $268be(pc) */
        if (Gl_0268BE(m, r) < 0) {
            return -1;
        }

        wr8(m, a4 + 0x00C9u, 8u);                  /* 0x026736 move.b #$8,$c9(a4) */
        wr32(m, a4 + 0x00C0u, 0x00026744u);        /* 0x02673C move.l #$26744,$c0(a4) */
        r->d[0] = 0x34u;                           /* 0x026744 moveq #$34,d0 */
        push_long(m, r, 0x0002674Au);              /* 0x026746 jsr $2683a(pc) */
        if (Gl_02683A(m, r) < 0) {
            return -1;
        }
        {
            uint8_t c9 = (uint8_t)(rd8(m, a4 + 0x00C9u) - 1u); /* 0x02674A subq.b #1,$c9(a4) */
            wr8(m, a4 + 0x00C9u, c9);
            if ((int8_t)c9 >= 0) {                 /* 0x02674E bpl.b $26788 */
                return Gl_026788(m, r);
            }
        }

        /* 0x026750..0x026786 (no capture reaches it yet, not counted) */
        a0 = 0x0061C204u;
        if (rd16(m, a4) != 0u) {
            a0 = 0x0061C804u;
        }
        r->a[1] = 0x00026910u;
        push_long(m, r, 0x0002676Cu);
        sub_001D72(m, r, a0, 0x00026910u);
        wr8(m, a4 + 0x00C9u, 8u);
        wr32(m, a4 + 0x00C0u, 0x0002677Au);
        r->d[0] = 0x34u;
        push_long(m, r, 0x00026780u);
        if (Gl_02683A(m, r) < 0) {
            return -1;
        }
        {
            uint8_t c9 = (uint8_t)(rd8(m, a4 + 0x00C9u) - 1u);
            wr8(m, a4 + 0x00C9u, c9);
            if ((int8_t)c9 >= 0) {
                return Gl_026788(m, r);
            }
        }
    }
}
