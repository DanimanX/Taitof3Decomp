/* ROM 0x04EED0: spawn the object's shadow/afterimage every A4+0x8B frames.
 * The shadow is placed at the object position with a pseudo-random x offset
 * derived from the frame counter A5-0x7F0A, and a fixed y lift of 0xE00. */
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

    /* pool full: 0x03A3D6/0x03A3F4 move.l (a7)+,d7 ; suba.l a1,a1 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

alloc:
    /* 0x03A3FC move.w d3,(a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A3FE move.l $ec4c(a16,d3.w*4),$4(a1)  (base 0x03904C) */
    wr32(m, a1 + 4u, rd32(m, 0x003904Cu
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

int Gl_04EED0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d4;
    uint16_t d2;

    if (rd8(m, a4 + 0x8Bu) != 0u) {         /* 0x04EED0 tst.b $8b(a4) ; beq.b $4eede */
        uint8_t v = (uint8_t)(rd8(m, a4 + 0x8Bu) - 1u);
        wr8(m, a4 + 0x8Bu, v);              /* 0x04EED6 subq.b #$1,$8b(a4) */
        r->a[7] += 4u;                      /* 0x04EEDA bra.w $4ef4a ; rts */
        return 0;
    }

    wr8(m, a4 + 0x8Bu, rd8(m, a4 + 0x8Cu)); /* 0x04EEDE move.b $8c(a4),$8b(a4) */
    d2 = 0;                                 /* 0x04EEE4 moveq #$0,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;

    /* 0x04EEE6 move.w -$7f0a(a5),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x7F0Au);

    for (;;) {
        /* 0x04EEEA ror.l #$3,d1 */
        r->d[1] = (r->d[1] >> 3) | (r->d[1] << 29);
        /* 0x04EEEC move.l d1,d4 ; 0x04EEEE add.w $2(a4),d4 ; 0x04EEF2 andi.l #$7f,d4 */
        d4 = (r->d[1] & 0xFFFF0000u)
           | (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, a4 + 2u));
        d4 &= 0x0000007Fu;
        r->d[4] = d4;
        /* 0x04EEF8 move.b $8a(a4),d0 ; 0x04EEFC sub.b d4,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u)
                | (uint8_t)(rd8(m, a4 + 0x8Au) - (d4 & 0xFFu));
        if ((r->d[0] & 0x80u) != 0u) {      /* 0x04EEFE bpl.b $4ef02 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u)
                    | (uint8_t)(0u - (r->d[0] & 0xFFu)); /* 0x04EF00 neg.b d0 */
        }
        /* 0x04EF02 cmpi.b #$15,d0 ; bge.b $4ef12 */
        if ((uint8_t)r->d[0] >= 0x15u)
            break;
        d2 = (uint16_t)(d2 + 1u);           /* 0x04EF08 addq.w #$1,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((int16_t)d2 >= 4)               /* 0x04EF0A cmpi.w #$4,d2 ; bge.b $4ef12 */
            break;
        /* 0x04EF10 bra.b $4eeea */
    }

    d4 = r->d[4] & 0x7Fu;
    wr8(m, a4 + 0x8Au, (uint8_t)d4);        /* 0x04EF12 move.b d4,$8a(a4) */
    /* 0x04EF16 ext.w d4 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)d4;
    /* 0x04EF18 move.w d4,d3 ; 0x04EF1A add.w d4,d4 ; 0x04EF1C add.w d3,d4
     * 0x04EF1E asr.w #$2,d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (d4 & 0xFFFFu);
    d4 = (d4 & 0xFFFF0000u)
       | (uint16_t)((d4 & 0xFFFFu) + (d4 & 0xFFFFu));
    d4 = (d4 & 0xFFFF0000u)
       | (uint16_t)((d4 & 0xFFFFu) + (r->d[3] & 0xFFFFu));
    d4 = (d4 & 0xFFFF0000u)
       | (uint16_t)((int16_t)(d4 & 0xFFFFu) >> 2);
    /* 0x04EF20 subi.b #$2f,d4 ; 0x04EF24 addi.b #$40,d4 */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)((d4 & 0xFFu) - 0x2Fu);
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)((d4 & 0xFFu) + 0x40u);
    /* 0x04EF28 swap d4 ; 0x04EF2A move.b #$4,d4 */
    d4 = (d4 << 16) | (d4 >> 16);
    d4 = (d4 & 0xFFFFFF00u) | 0x04u;
    r->d[4] = d4;

    /* 0x04EF2E movem.l $8(a4),d0-d2 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x04EF34 addi.l #$0,d0 */
    r->d[0] += 0u;
    /* 0x04EF3A addi.l #$e00,d1 */
    r->d[1] += 0x00000E00u;
    /* 0x04EF40 move.w #$2a,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x002Au;

    push_long(m, r, 0x04EF4Au);             /* 0x04EF44 jsr $3a3b8.l */
    if (sub_03A3B8(m, r) != 0)
        return -1;

    /* 0x04EF4A rts */
    r->a[7] += 4u;
    return 0;
}
