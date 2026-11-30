/* ROM 0x0AFC24: spawn a sparkle object from the pool at A5-0x55B8 through the
 * free-slot search 0x0174B2 (see below). */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

/* ROM 0x0AFC24: spawn the letter-confirm sparkle (object 0x88 from the
 * 0x48-entry pool at A5-0x55B8) at x = SP+4, y = SP+6, value SP+8 (< 0x14D);
 * returns it in A3 with carry clear (r->sr bit 0), carry set when none is free. */
int Bb_0AFC24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a3;

    if ((int16_t)rd16(m, sp + 8u) >= 0x14D)    /* 0x0AFC24 cmpi.w #$14d,8(a7) ; bge */
        goto fail;
    wr16(m, a5 + 0x6D2Cu, (uint16_t)((rd16(m, a5 + 0x6D2Cu) + 1u) & 0x7Fu)); /* 0x0AFC2E-0x0AFC32 */
    r->a[7] -= 4u; wr32(m, r->a[7], a5 - 0x55B8u); /* 0x0AFC38 pea */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0040u);  /* 0x0AFC3C */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0047u);  /* 0x0AFC40 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0AFC44 */
    push_long(m, r, 0x000AFC50u);              /* 0x0AFC4A jsr 0x0174B2 */
    h_0174B2(m, r);
    a3 = rd32(m, r->a[7]);                     /* 0x0AFC50 movea.l (a7),a3 */
    r->a[7] += 0x0Cu;                          /* 0x0AFC52 lea $c(a7),a7 */
    r->a[3] = a3;
    if (a3 == 0u)                              /* 0x0AFC56 cmpa.l #0,a3 */
        goto fail;
    wr32(m, a3, 0u);                           /* 0x0AFC5E */
    wr8(m, a3, 0x88u);                         /* 0x0AFC60 */
    wr8(m, a3 + 2u, 0x40u);                    /* 0x0AFC64 */
    wr16(m, a3 + 4u, 0u);                      /* 0x0AFC6A */
    wr32(m, a3 + 6u, 0u);                      /* 0x0AFC6E */
    wr32(m, a3 + 0x0Au, 0u);                   /* 0x0AFC72 */
    wr8(m, a3 + 0x0Eu, 0u);                    /* 0x0AFC76 */
    wr16(m, a3 + 0x10u, 0u);                   /* 0x0AFC7A */
    wr16(m, a3 + 0x18u, 0x1717u);              /* 0x0AFC7E */
    wr16(m, a3 + 0x16u, 0u);                   /* 0x0AFC84 */
    wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6D2Cu) + 0xFD00u)); /* 0x0AFC88-0x0AFC8E */
    wr16(m, a3 + 0x0Au, rd16(m, sp + 4u));     /* 0x0AFC94 */
    wr16(m, a3 + 6u, rd16(m, sp + 6u));        /* 0x0AFC9A */
    wr16(m, a3 + 0x22u, rd16(m, sp + 8u));     /* 0x0AFCA0 */
    wr32(m, a3 + 0x24u, 0u);                   /* 0x0AFCA6 */
    wr32(m, a3 + 0x1Eu, rd32(m, a3 + 0x0Au));  /* 0x0AFCAA */
    wr32(m, a3 + 0x1Au, rd32(m, a3 + 6u));     /* 0x0AFCB0 */
    r->sr = (uint16_t)(r->sr & ~1u);           /* 0x0AFCB6 andi.b #$fe,ccr */
    r->a[7] += 4u;                             /* 0x0AFCBA rts */
    return 0;
fail:
    r->sr = (uint16_t)(r->sr | 1u);            /* 0x0AFCBC ori.b #1,ccr */
    r->a[7] += 4u;                             /* 0x0AFCC0 rts */
    return 0;
}

