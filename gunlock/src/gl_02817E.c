/* ROM 0x02817E: emit a sprite/display entry via 0x02CD04 at A4+4/A4+8 with D3=0xE2 */
#include "gl_auto.h"

/* ROM 0x02CD04: push a sprite command record into the -0x199C(A5) list */
static int sub_02CD04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);           /* 0x02CD04 movea.l -$199c(a5),a1 */
    int32_t d0, d1;

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                       /* 0x02CD08 cmpa.l #$406b6a,a1 ; bcc.b $2cd36 */
        r->d[0] = set_word(r->d[0], 0x07FFu);      /* 0x02CD36 (no capture reaches it yet, not counted) */
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;                             /* 0x02CD42 rts */
        return 0;
    }

    wr16(m, a5 - 0x1998u,
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));  /* 0x02CD10 addq.w #$1,-$1998(a5) */
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)); /* 0x02CD14 sub.l -$2968(a5),d0 */
    d0 >>= 8;                                      /* 0x02CD18 asr.l #$8,d0 */
    r->d[0] = (uint32_t)d0;
    d1 = (int32_t)r->d[1] >> 8;                    /* 0x02CD1A asr.l #$8,d1 */
    r->d[1] = (uint32_t)d1;

    wr16(m, a1, 0u);                               /* 0x02CD1C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                               /* 0x02CD1E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02CD20 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d0);                     /* 0x02CD22 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d1);                     /* 0x02CD24 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02CD26 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02CD28 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032652u);                      /* 0x02CD2A move.l #$32652,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);                     /* 0x02CD30 move.l a1,-$199c(a5) */
    r->a[7] += 4u;                                 /* 0x02CD34 rts */
    return 0;
}

int Gl_02817E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[3] = set_word(r->d[3], 0x00E2u);          /* 0x02817E move.w #$e2,d3 */
    r->d[0] = rd32(m, a4 + 4u);                    /* 0x028182 move.l $4(a4),d0 */
    r->d[1] = rd32(m, a4 + 8u);                    /* 0x028186 move.l $8(a4),d1 */
    r->a[0] = 0x000C0566u;                         /* 0x02818A lea.l $c0566.l,a0 */
    if (rd16(m, 0x000FFFFEu) != 1u) {              /* 0x028190 cmpi.w #$1,$ffffe.l ; beq.b $281a0 */
        r->a[0] = 0x000C0560u;                     /* 0x02819A lea.l $c0560.l,a0 */
    }
    return sub_02CD04(m, r);                       /* 0x0281A0 jmp $2cd04.l */
}
