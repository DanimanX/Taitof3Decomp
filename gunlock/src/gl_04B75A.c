/* ROM 0x04B75A: free sprite/hitbox flags via 0x30880, clear A4+0, pop caller return address and return */
#include "gl_auto.h"

/* 0x0308A4: for bit index D1 = 0..D2-1, set (A1)=0xFF if bit D1 of D0 is set, stepping A1 by 0x1C0 */
static int sub_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = 0u; /* 0x0308A4  moveq #$0, d1 */
    uint16_t d2 = (uint16_t)r->d[2];

    r->d[1] = d1;
    do {
        /* 0x0308A6  btst.l d1, d0 ; 0x0308A8  beq.b $308ac */
        if ((r->d[0] & (1u << (d1 & 31u))) != 0u) {
            /* 0x0308AA  st.b (a1) */
            wr8(m, r->a[1], 0xFFu);
        }
        /* 0x0308AC  lea.l $1c0(a1), a1 */
        r->a[1] += 0x1C0u;
        /* 0x0308B0  addq.w #$1, d1 */
        d1 = (d1 + 1u) & 0xFFFFu;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        /* 0x0308B2  cmp.w d2, d1 ; 0x0308B4  bcs.b $308a6 */
    } while ((uint16_t)d1 < d2);

    /* 0x0308B6  rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x030880: release sprite/hitbox slots indicated by A4+0x3C and A4+0x3E, then clear A4+0x3C..0x3F */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu; /* 0x030880  lea.l $3c(a4), a0 */
    uint8_t b;

    r->a[0] = a0;
    r->d[2] = 8u; /* 0x030884  moveq #$8, d2 */

    /* 0x030886  move.b (a0), d0 ; 0x030888  beq.b $30892 */
    b = rd8(m, a0);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {
        /* 0x03088A  lea.l $464a(a5), a1 */
        r->a[1] = a5 + 0x464Au;
        /* 0x03088E  jsr $308a4(pc) */
        push_long(m, r, 0x030892u);
        sub_0308A4(m, r);
    }

    /* 0x030892  move.b $2(a0), d0 ; 0x030896  beq.b $308a0 */
    b = rd8(m, a0 + 2u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {
        /* 0x030898  lea.l $544a(a5), a1 */
        r->a[1] = a5 + 0x544Au;
        /* 0x03089C  jsr $308a4(pc) */
        push_long(m, r, 0x0308A0u);
        sub_0308A4(m, r);
    }

    /* 0x0308A0  clr.l (a0) */
    wr32(m, a0, 0u);
    /* 0x0308A2  rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_04B75A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x04B75A  jsr $30880.l */
    push_long(m, r, 0x04B760u);
    sub_030880(m, r);

    /* 0x04B760  clr.w (a4) */
    wr16(m, r->a[4], 0u);

    /* 0x04B762  addq.w #$4, a7 */
    r->a[7] += 4u;

    /* 0x04B764  rts */
    r->a[7] += 4u;
    return 0;
}
