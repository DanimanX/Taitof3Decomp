/* ROM 0x05C238: allocate an object slot of type 0x3F via 0x03A3B8, point it at
 * A4 (word at (A4) -> +0x34, A4 -> +0x3C) and clear 36 8-byte records at +0x60. */
#include "gl_auto.h"

/* ROM 0x03A3B8: pop one free object slot (entry 0 in the 0x180-byte table at
 * 0x414208 upwards, or 0x418A08 downwards depending on the toggled flag byte at
 * A5+0x6209) and initialise it for type D3; returns the slot in A1 (0 = full). */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A3B8 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);        /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                       /* 0x03A3DE lea $418a08.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A3E4 move.w #$2f, d7 */
        do {
            a1 -= 0x180u;                       /* 0x03A3E8 lea -$180(a1), a1 */
            if (rd16(m, a1) == 0u) {            /* 0x03A3EC tst.w (a1) */
                found = 1;                      /* 0x03A3EE beq.b $3a3fc */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A3F0 dbra d7, $3a3e8 */
    } else {
        a1 = 0x00414208u;                       /* 0x03A3C0 lea $414208.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A3C6 move.w #$2f, d7 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A3CA tst.w (a1) */
                found = 1;                      /* 0x03A3CC beq.b $3a3fc */
                break;
            }
            a1 += 0x180u;                       /* 0x03A3CE lea $180(a1), a1 */
        } while (--d7 != 0xFFFFu);              /* 0x03A3D2 dbra d7, $3a3ca */
    }

    if (found) {                                /* 0x03A3FC */
        wr16(m, a1, d3);                        /* 0x03A3FC move.w d3, (a1) */
        /* 0x03A3FE move.l $ec4c(pc, d3.w*4), 4(a1): table 0x3904C + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A406 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 move.w #$7ff, $26(a1) */
    } else {
        a1 = 0u;                                /* 0x03A3D8 / 0x03A3F6 suba.l a1, a1 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 8u;                              /* pop d7, then the rts pops the return address */
    r->a[1] = a1;
    return 0;
}

int Gl_05C238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d1;

    r->d[3] = 0x0000003Fu;                      /* 0x05C238 moveq #$3f, d3 */
    push_long(m, r, 0x0005C240u);               /* 0x05C23A jsr $3a3b8.l */
    sGl_03A3B8(m, r);
    if (r->a[1] == 0u) {                        /* 0x05C240 beq.b $5c25e */
        r->a[7] += 4u;                          /* 0x05C25E rts */
        return 0;
    }

    wr16(m, r->a[1] + 0x34u, rd16(m, a4));      /* 0x05C242 move.w (a4), $34(a1) */
    wr32(m, r->a[1] + 0x3Cu, a4);               /* 0x05C246 move.l a4, $3c(a1) */
    a0 = r->a[1] + 0x60u;                       /* 0x05C24A lea $60(a1), a0 */
    r->d[1] = 0x00000023u;                      /* 0x05C24E moveq #$23, d1 */
    r->d[0] = 0u;                               /* 0x05C250 moveq #$0, d0 */
    d1 = 0x0023u;
    do {                                        /* 0x05C252..0x05C258 */
        wr8(m, a0, (uint8_t)r->d[0]);           /* 0x05C252 move.b d0, (a0) */
        a0 += 8u;                               /* 0x05C254 lea $8(a0), a0 */
    } while (--d1 != 0xFFFFu);                  /* 0x05C258 dbra d1, $5c252 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;     /* 0x05C25C tst.w d1 */

    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x05C25E rts */
    return 0;
}
