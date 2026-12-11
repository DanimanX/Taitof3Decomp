/* ROM 0x082F48: spawn a type-0x1C effect object at (A4+8 + 0x6000, A4+12 + 0x1800)
 * through the 0x414208.. slot allocator, with handler 0x82F90, speed 0x40 and
 * d4 = 0x1C0000 | (word at A5-0x7F08 & 3) as its parameter long. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a free 0x180-byte object slot (upward scan from
 * 0x414208 or downward from 0x418A08, direction toggled by A5+0x6209) and
 * initialize type D3, coords D0-D2, param D4.  A1 = slot or 0 on failure. */
static void gl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w;
    uint8_t tog;

    /* 0x03A3B8 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);

    /* 0x03A3BA not.b $6209(a5) ; 0x03A3BE bmi.b $3a3de */
    tog = (uint8_t)(~rd8(m, a5 + 0x6209u));
    wr8(m, a5 + 0x6209u, tog);

    if ((int8_t)tog >= 0) {
        /* 0x03A3C0 lea.l $414208.l, a1 ; 0x03A3C6 move.w #$2f, d7 */
        a1 = 0x414208u;
        d7w = 0x2Fu;
        while (1) {
            /* 0x03A3CA tst.w (a1) ; 0x03A3CC beq.b $3a3fc */
            if (rd16(m, a1) == 0u) break;
            /* 0x03A3CE lea.l $180(a1), a1 ; 0x03A3D2 dbra d7, $3a3ca */
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3D6 move.l (a7)+, d7 ; 0x03A3D8 suba.l a1, a1 ; 0x03A3DC rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return;
            }
        }
    } else {
        /* 0x03A3DE lea.l $418a08.l, a1 ; 0x03A3E4 move.w #$2f, d7 */
        a1 = 0x418A08u;
        d7w = 0x2Fu;
        while (1) {
            /* 0x03A3E8 lea.l -$180(a1), a1 ; 0x03A3EC tst.w (a1) ; 0x03A3EE beq.b $3a3fc */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) break;
            /* 0x03A3F0 dbra d7, $3a3e8 */
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3F4 move.l (a7)+, d7 ; 0x03A3F6 suba.l a1, a1 ; 0x03A3FA rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return;
            }
        }
    }

    /* 0x03A3FC move.w d3, (a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A3FE move.l $ec4c(pc, d3.w * 4), $4(a1)  (table base 0x03904C) */
    wr32(m, a1 + 4u, rd32(m, 0x03904Cu + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0xCu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    /* 0x03A410 clr.l $3c(a1) ; 0x03A414 clr.w $34(a1) ; 0x03A418 clr.w $3a(a1) */
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff, $24(a1) ; 0x03A422 move.w #$7ff, $26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);

    /* 0x03A428 move.l (a7)+, d7 ; 0x03A42A tst.l a1 ; 0x03A42C rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;
}

int Gl_082F48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    /* 0x082F48 move.l $8(a4), d0 ; 0x082F4C addi.l #$6000, d0 */
    r->d[0] = rd32(m, a4 + 0x8u) + 0x6000u;
    /* 0x082F52 move.l $c(a4), d1 ; 0x082F56 addi.l #$1800, d1 */
    r->d[1] = rd32(m, a4 + 0xCu) + 0x1800u;
    /* 0x082F5C moveq #$0, d2 ; 0x082F5E moveq #$f, d3 */
    r->d[2] = 0u;
    r->d[3] = 0xFu;
    /* 0x082F60 move.w #$1c, d4 ; 0x082F64 swap d4 ; 0x082F66 move.w -$7f08(a5), d4
     * 0x082F6A andi.w #$3, d4 */
    w = (uint16_t)(rd16(m, a5 - 0x7F08u) & 0x3u);
    r->d[4] = 0x001C0000u | (uint32_t)w;

    /* 0x082F6E jsr $3a3b8.l */
    push_long(m, r, 0x082F74u);
    gl_03A3B8(m, r);

    /* 0x082F74 beq.b $82f8e (flags from the callee's final tst.l a1) */
    if (r->a[1] == 0u) {
        /* 0x082F8E rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x082F76 move.l #$82f90, $28(a1) */
    wr32(m, r->a[1] + 0x28u, 0x00082F90u);
    /* 0x082F7E clr.l $18(a1) ; 0x082F82 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x082F86 move.l #$40, $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0x40u);

    /* 0x082F8E rts */
    r->a[7] += 4u;
    return 0;
}
