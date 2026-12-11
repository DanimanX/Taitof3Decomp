/* ROM 0x08E24A: arm object slot type 0x0B with D0 = 0 (second laser slot).
 *
 *   D0 = 0 ; A0 = 0x91132 (PC-relative parameter block)
 *   if the word at A4+0x21A is negative: 0x3BBAA puts A0 in the slot's +0x64
 *   and the "8(A4)" pointer in +0x60; otherwise A2 = A4+0x90 is used instead
 *   of 8(A4). Then clear bit 5 of the flag byte at A4+0x23F and tear down the
 *   two laser bookkeeping blocks at A4+0x130 and A4+0x128 through 0x30884. */
#include "gl_auto.h"

/* 0x03A3B8: allocate the first free 0x180-byte object slot (scanning up from
 * 0x414208 or down from 0x418A08 depending on the direction flag at A5+0x6209,
 * toggled on every call), fill it from D3's type table entry and the incoming
 * D0/D1/D2/D4, and leave its address in A1. Returns 1 when a slot was found,
 * 0 otherwise (A1 = 0). */
static int s0B3A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0u;
    uint16_t d7w;
    uint16_t d3w = (uint16_t)r->d[3];
    uint8_t flag;

    push_long(m, r, r->d[7]);                          /* 0x03A3B8 move.l d7,-(a7) */
    flag = (uint8_t)~rd8(m, a5 + 0x6209u);             /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, flag);

    if ((flag & 0x80u) != 0u) {                        /* 0x03A3BE bmi.b $3a3de */
        /* 0x03A3DE (no capture reaches it yet, not counted) */
        a1 = 0x00418A08u;
        d7w = 0x002Fu;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u)
                goto found;
            d7w = (uint16_t)(d7w - 1u);                /* 0x03A3F0 dbra d7,$3a3e8 */
            if (d7w == 0xFFFFu)
                break;
        }
    } else {
        /* 0x03A3C0 lea.l $414208.l,a1 ; 0x03A3C6 move.w #$2f,d7 */
        a1 = 0x00414208u;
        d7w = 0x002Fu;
        for (;;) {
            if (rd16(m, a1) == 0u)                     /* 0x03A3CA tst.w (a1) ; 0x03A3CC beq */
                goto found;
            a1 += 0x180u;                              /* 0x03A3CE lea.l $180(a1),a1 */
            d7w = (uint16_t)(d7w - 1u);                /* 0x03A3D2 dbra d7,$3a3ca */
            if (d7w == 0xFFFFu)
                break;
        }
    }

    /* no free slot: D7 is restored, A1 zeroed, Z set */
    r->d[7] = rd32(m, r->a[7]);                        /* 0x03A3D6 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = 0u;                                      /* 0x03A3D8 suba.l a1,a1 */
    r->a[7] += 4u;                                     /* 0x03A3DC rts */
    return 0;

found:
    r->a[1] = a1;
    wr16(m, a1, d3w);                                  /* 0x03A3FC move.w d3,(a1) */
    /* 0x03A3FE move.l (d16,PC,D3.w*4),$4(a1): table at 0x3904C (base = the
     * address of the base-displacement word, 0x3A400, minus 0x13B4). */
    wr32(m, a1 + 4u,
         rd32(m, 0x003904Cu + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    wr32(m, a1 + 8u, r->d[0]);                         /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                      /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                           /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                           /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                           /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                      /* 0x03A41C move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                      /* 0x03A422 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                        /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x03A42C rts */
    return 1;
}

/* 0x03BBAA: allocate slot type 0x0B with D4 = (A4+0x46 high word):D0.w and,
 * when a slot was found, attach A0 at +0x64 and A4+8 at +0x60. */
static void s0B3BBAA(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = rd32(m, r->a[4] + 0x46u);                /* 0x03BBAA move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x03BBAE move.w d0,d4 */
    r->d[3] = 0xBu;                                    /* 0x03BBB0 moveq #$b,d3 */

    push_long(m, r, 0x03BBB8u);                        /* 0x03BBB2 jsr $3a3b8.l */
    if (!s0B3A3B8(m, r)) {
        r->a[7] += 4u;                                 /* 0x03BBC6 rts */
        return;
    }
    wr32(m, r->a[1] + 0x64u, r->a[0]);                 /* 0x03BBBA move.l a0,$64(a1) */
    r->a[0] = r->a[4] + 8u;                            /* 0x03BBBE lea.l $8(a4),a0 */
    wr32(m, r->a[1] + 0x60u, r->a[0]);                 /* 0x03BBC2 move.l a0,$60(a1) */
    r->a[7] += 4u;                                     /* 0x03BBC6 rts */
}

/* 0x03BBC8: same allocation, but the slot's +0x60 field takes A2. */
static void s0B3BBC8(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = rd32(m, r->a[4] + 0x46u);                /* 0x03BBC8 move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x03BBCC move.w d0,d4 */
    r->d[3] = 0xBu;                                    /* 0x03BBCE moveq #$b,d3 */

    push_long(m, r, 0x03BBD6u);                        /* 0x03BBD0 jsr $3a3b8.l */
    if (!s0B3A3B8(m, r)) {
        r->a[7] += 4u;                                 /* 0x03BBE0 rts */
        return;
    }
    wr32(m, r->a[1] + 0x64u, r->a[0]);                 /* 0x03BBD8 move.l a0,$64(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[2]);                 /* 0x03BBDC move.l a2,$60(a1) */
    r->a[7] += 4u;                                     /* 0x03BBE0 rts */
}
int Gl_08E24A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0u;                                      /* 0x08E24A moveq #$0,d0 */
    r->a[0] = 0x00091132u;                             /* 0x08E24C lea.l $91132(pc),a0 */
    if ((int16_t)rd16(m, a4 + 0x21Au) >= 0) {          /* 0x08E250 tst.w ; 0x08E254 bpl */
        r->a[2] = a4 + 0x90u;                          /* 0x08E25E lea.l $90(a4),a2 */
        push_long(m, r, 0x08E268u);                    /* 0x08E262 jsr $3bbc8.l */
        s0B3BBC8(m, r);
    } else {
        /* 0x08E256 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x08E25Cu);
        s0B3BBAA(m, r);
    }

    /* 0x08E268 bclr.b #$5,$23f(a4) */
    wr8(m, a4 + 0x23Fu, (uint8_t)(rd8(m, a4 + 0x23Fu) & ~0x20u));

    r->a[0] = a4 + 0x130u;                             /* 0x08E26E lea.l $130(a4),a0 */
    push_long(m, r, 0x08E278u);                        /* 0x08E272 jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;

    r->a[0] = a4 + 0x128u;                             /* 0x08E278 lea.l $128(a4),a0 */
    push_long(m, r, 0x08E282u);                        /* 0x08E27C jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                     /* 0x08E282 rts */
    return 0;
}
