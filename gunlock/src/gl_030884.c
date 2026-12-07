/* ROM 0x030884: mark all lock-on lasers targeting an object as target-lost and clear (A0) */
#include "gl_auto.h"

/* ROM 0x0308A4: set byte at A1 + i*0x1C0 to 0xFF for each bit i set in D0 (0..D2-1) */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d1w = 0u;

    r->d[1] = 0u;                                       /* 0x0308A4 moveq #$0, d1 */
    do {
        if ((d0 & (1u << (d1w & 31u))) != 0u) {         /* 0x0308A6 btst.l d1, d0 ; beq.b $308ac */
            wr8(m, a1, 0xFFu);                          /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;                                   /* 0x0308AC lea.l $1c0(a1), a1 */
        r->a[1] = a1;
        d1w = (uint16_t)(d1w + 1u);                     /* 0x0308B0 addq.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1w);
    } while (d1w < d2w);                                /* 0x0308B2 cmp.w d2, d1 ; bcs.b $308a6 */
    r->a[7] += 4u;                                      /* 0x0308B6 rts */
}

int Gl_030884(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t b;

    r->d[2] = 8u;                                       /* 0x030884 moveq #$8, d2 */
    b = rd8(m, a0);                                     /* 0x030886 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                      /* 0x030888 beq.b $30892 */
        r->a[1] = a5 + 0x464Au;                         /* 0x03088A lea.l $464a(a5), a1 */
        push_long(m, r, 0x00030892u);                   /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }

    b = rd8(m, a0 + 2u);                                /* 0x030892 move.b $2(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                      /* 0x030896 beq.b $308a0 */
        /* 0x030898 (no capture reaches it yet, not counted) */
        r->a[1] = a5 + 0x544Au;
        push_long(m, r, 0x000308A0u);
        sGl_0308A4(m, r);
    }

    wr32(m, a0, 0u);                                    /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                      /* 0x0308A2 rts */
    return 0;
}
