/* ROM 0x004378: if entry table[arg0] has type <= 1 and active flag at A5-0x1B54, emit a 4-byte 0x488 packet to C00480 ring. */
#include "pb_auto.h"

/* ROM 0x003C32: copy a length-prefixed packet from A5-0x1AD4 into the 0x400-byte ring buffer at A1 indexed by D1.w. */
static int Pb_003C32_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x1AD4u;                   /* 0x003C32 lea.l -$1ad4(a5), a2 */
    uint32_t d1 = r->d[1];
    uint32_t d0 = rd8(m, a2);                     /* 0x003C36-0x003C38 moveq #$0, d0 ; move.b (a2)+, d0 */

    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, (uint8_t)d0); /* 0x003C3A move.b d0, (a1, d1.w) */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x003C3E subq.w #$1, d0 */
    for (;;) {                                    /* 0x003C40 bra.b $3c46 */
        uint16_t cnt;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu); /* 0x003C46-0x003C48 addq.w #$1, d1 ; andi.w #$3ff, d1 */
        cnt = (uint16_t)(d0 - 1u);                /* 0x003C4C dbra d0, $3c42 */
        d0 = (d0 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a2)); /* 0x003C42 move.b (a2)+, (a1, d1.w) */
        a2 += 1u;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;                                /* 0x003C50 rts */
    return 0;
}

int Pb_004378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0, a1, a2;
    uint16_t idx, w;
    uint8_t typ;

    /* 0x004378 movem.l d0-d1/a0-a2, -(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    idx = rd16(m, r->a[7] + 0x18u);               /* 0x00437C move.w $18(a7), d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | idx;
    d1 = r->d[1];
    a0 = rd32(m, a5 - 0x1B5Cu);                   /* 0x004380 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x004384 movea.l (a0, d0.w*4), a0 */
    typ = rd8(m, a0);                             /* 0x004388 move.b (a0)+, d0 */
    a0 += 1u;
    d0 = (d0 & 0xFFFFFF00u) | typ;

    if ((int8_t)typ <= 1) {                       /* 0x00438A-0x00438E cmpi.b #$1, d0 ; bgt.w $43c8 */
        d0 = rd8(m, a0) & 0x7Fu;                  /* 0x004392-0x004396 moveq #$0, d0 ; move.b (a0), d0 ; andi.w #$7f, d0 */
        a1 = a5 - 0x1B54u;                        /* 0x00439A lea.l -$1b54(a5), a1 */
        if (rd8(m, a1 + d0) != 0u) {              /* 0x00439E-0x0043A2 tst.b (a1, d0.w) ; beq.b $43c8 */
            a1 = 0x00C00000u;                     /* 0x0043A4 lea.l $c00000.l, a1 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0043AA-0x0043AE move.w $480(a1), d1 ; lsr.w #$1, d1 */
            a2 = a5 - 0x1AD4u;                    /* 0x0043B0 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0488u);                 /* 0x0043B4 move.w #$488, (a2)+ */
            a2 += 2u;
            wr8(m, a2, rd8(m, a0));               /* 0x0043B8 move.b (a0), (a2)+ */
            a2 += 1u;
            wr8(m, a2, rd8(m, r->a[7] + 0x1Bu));  /* 0x0043BA move.b $1b(a7), (a2)+ */
            a2 += 1u;

            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, 0x0043C2u);           /* 0x0043BE bsr.w $3c32 */
            Pb_003C32_helper(m, r);

            w = (uint16_t)(r->d[1] + r->d[1]);    /* 0x0043C2 add.w d1, d1 */
            wr16(m, a1 + 0x480u, w);              /* 0x0043C4 move.w d1, $480(a1) */
        }
    }

    /* 0x0043C8 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                            /* 0x0043CC rts */
    return 0;
}
