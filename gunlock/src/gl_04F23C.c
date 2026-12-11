/* ROM 0x04F23C: decrement object timer 0x42(A4), compute offset via 0x04F292,
 * spawn effect slot type 3 via 0x03A3B8, and loop or re-arm handler at 0x04F240. */
#include "gl_auto.h"

/* 0x03A3B8: take a free 0x180-byte slot from the effect pool at 0x414208
 * (or backwards from 0x418A08, direction toggled by A5+0x6209), fill it
 * from the 4-byte handler table at 0x3904C indexed by D3.w and return it
 * in A1 (0 when the pool is full). D0-D4 are the initial state, D7 is
 * saved/restored. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    /* 0x03A3B8 move.l d7,-(a7) */
    push_long(m, r, r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);    /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) != 0u) {               /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                   /* 0x03A3DE lea.l $418a08.l,a1 */
        d7 = 0x2Fu;                         /* 0x03A3E4 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x180u;                   /* 0x03A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u)          /* 0x03A3EC tst.w (a1) ; beq.b $3a3fc */
                goto alloc;
            d7 = (uint16_t)(d7 - 1u);       /* 0x03A3F0 dbra d7,$3a3e8 */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x00414208u;                   /* 0x03A3C0 lea.l $414208.l,a1 */
        d7 = 0x2Fu;                         /* 0x03A3C6 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u)          /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
                goto alloc;
            a1 += 0x180u;                   /* 0x03A3CE lea.l $180(a1),a1 */
            d7 = (uint16_t)(d7 - 1u);       /* 0x03A3D2 dbra d7,$3a3ca */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    /* 0x03A3D6/0x03A3F4 (no capture reaches it yet, not counted) */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

alloc:
    /* 0x03A3FC move.w d3,(a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A3FE move.l $ec4c(a16,d3.w*4),$4(a1)  (base 0x03904C) */
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu
                            + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    /* 0x03A410 clr.l $3c(a1) ; 0x03A414 clr.w $34(a1) ; 0x03A418 clr.w $3a(a1) */
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff,$24(a1) ; 0x03A422 move.w #$7ff,$26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    /* 0x03A428 move.l (a7)+,d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A42A tst.l a1 ; 0x03A42C rts */
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

int Gl_04F23C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b;
    uint16_t w;

    /* 0x04F23C subq.b #$1, $42(a4) */
    b = (uint8_t)(rd8(m, a4 + 0x42u) - 1u);
    wr8(m, a4 + 0x42u, b);

    for (;;) {
        /* 0x04F240 move.l $40(a4), d4 ; 0x04F244 andi.l #$ff0000, d4 */
        r->d[4] = rd32(m, a4 + 0x40u) & 0x00FF0000u;
        /* 0x04F24A tst.b $42(a4) ; bne.b $4f258 */
        if (rd8(m, a4 + 0x42u) == 0u) {
            /* 0x04F250 rol.l #$8, d4 */
            r->d[4] = (r->d[4] << 8) | (r->d[4] >> 24);
            /* 0x04F252 move.b $40(a4), d4 */
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x40u);
            /* 0x04F256 ror.l #$8, d4 */
            r->d[4] = (r->d[4] >> 8) | (r->d[4] << 24);
        }

        /* 0x04F258 jsr $4f292(pc) */
        push_long(m, r, 0x0004F25Cu);
        if (Gl_04F292(m, r) < 0)
            return -1;

        /* 0x04F25E move.l #$c000, d1 ; 0x04F264 moveq #$0, d2 ; 0x04F266 move.w #$3, d3 */
        r->d[1] = 0x0000C000u;
        r->d[2] = 0u;
        r->d[3] = set_word(r->d[3], 3u);

        /* 0x04F26A jsr $3a3b8.l */
        push_long(m, r, 0x0004F270u);
        if (sub_03A3B8(m, r) < 0)
            return -1;

        /* 0x04F270 subq.b #$1, $42(a4) ; bpl.b $4f27a */
        b = (uint8_t)(rd8(m, a4 + 0x42u) - 1u);
        wr8(m, a4 + 0x42u, b);
        if ((int8_t)b < 0) {
            /* 0x04F276 clr.w (a4) ; 0x04F278 rts */
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }

        /* 0x04F27A moveq #$0, d0 ; 0x04F27C move.b $43(a4), d0 ; 0x04F280 subq.w #$1, d0 ; bmi.b $4f240 */
        w = (uint16_t)((uint16_t)rd8(m, a4 + 0x43u) - 1u);
        r->d[0] = (uint32_t)w;
        if ((int16_t)w >= 0)
            break;
    }

    /* 0x04F284 move.w d0, $34(a4) ; 0x04F288 move.l #$4f240, $4(a4) ; 0x04F290 rts */
    wr16(m, a4 + 0x34u, w);
    wr32(m, a4 + 4u, 0x0004F240u);
    r->a[7] += 4u;
    return 0;
}
