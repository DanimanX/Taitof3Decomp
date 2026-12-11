/* ROM 0x08102C: spawn one object of a rotating ring -- the counter at A4+0xB0
 * picks entry (D0 offset, D1 base offset, D3 type) from the three word tables
 * before this routine, then 0x3A606 allocates a slot from the 0x41C608 /
 * 0x41DE08 pool and the new object gets its speed fields cleared. */
#include "gl_auto.h"

/* 0x3A606: allocate a 0x80-byte slot (48 of them, upward from 0x41C608 or
 * downward from 0x41DE08 depending on the toggle byte at A5+0x620D), seed it
 * from D3 and the ROM pointer table at 0x394B4 + D3.w*4. Returns 1 (Z=0) if a
 * slot was found, 0 (Z=1) otherwise; D7 is restored either way. */
static int h3A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3], d7 = r->d[7];
    uint32_t a1 = r->a[1], a5 = r->a[5];
    uint8_t t;
    int i, found = 0;

    push_long(m, r, d7);                           /* 0x03A606 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x620Du);            /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, t);
    if ((t & 0x80u) != 0u) {                       /* 0x03A60C bmi 0x3A62C */
        a1 = 0x41DE08u;                            /* 0x03A62C lea $41de08.l,a1 */
        d7 = 0x2Fu;                                /* 0x03A632 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            a1 -= 0x80u;                           /* 0x03A636 lea -$80(a1),a1 */
            if (rd16(m, a1) == 0u) {               /* 0x03A63A tst.w (a1) ; beq */
                found = 1;
                break;
            }
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A63E dbra */
        }
    } else {
        a1 = 0x41C608u;                            /* 0x03A60E lea $41c608.l,a1 */
        d7 = 0x2Fu;                                /* 0x03A614 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            if (rd16(m, a1) == 0u) {               /* 0x03A618 tst.w (a1) ; beq */
                found = 1;
                break;
            }
            a1 += 0x80u;                           /* 0x03A61C lea $80(a1),a1 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A620 dbra */
        }
    }

    if (found) {
        wr16(m, a1, d3 & 0xFFFFu);                 /* 0x03A64A move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x0394B4u + (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu) * 4u));
                                                   /* 0x03A64C move.l tbl(pc,d3.w*4),$4(a1) */
        wr32(m, a1 + 8u, r->d[0]);                 /* 0x03A654 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);              /* 0x03A65A */
        wr32(m, a1 + 0x3Cu, 0u);                   /* 0x03A65E */
        wr16(m, a1 + 0x34u, 0u);                   /* 0x03A662 */
        wr16(m, a1 + 0x3Au, 0u);                   /* 0x03A666 */
        wr16(m, a1 + 0x24u, 0x07FFu);              /* 0x03A66A */
        wr16(m, a1 + 0x26u, 0x07FFu);              /* 0x03A670 */
    }
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] = sp + 4u;                             /* the rts pops the jsr return address */
    if (!found) {
        r->a[1] = 0u;                              /* 0x03A626/0x03A644 suba.l a1,a1 */
        return 0;                                  /* tst.l a1 -> Z=1 */
    }
    r->a[1] = a1;
    return 1;                                      /* tst.l a1 -> Z=0 */
}

int Gl_08102C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4] + 1u;                    /* 0x08102C btst.l d0,(a4)+ */
    uint16_t d7w, e0, e1, e3;
    int16_t idx;

    r->a[4] = a4;

    d7w = rd16(m, a4 + 0xB0u);                     /* 0x08102E move.w $b0(a4),d7 */
    wr16(m, a4 + 0xB0u, (uint16_t)(d7w + 1u));     /* 0x081032 addq.w #1,$b0(a4) */
    d7w &= 7u;                                     /* 0x081036 andi.w #$7,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    idx = (int16_t)d7w;

    e0 = rd16(m, 0x080FECu + (uint32_t)(int32_t)idx * 2u); /* 0x08103A */
    e1 = rd16(m, 0x080FFCu + (uint32_t)(int32_t)idx * 2u); /* 0x08103E */
    e3 = rd16(m, 0x08100Cu + (uint32_t)(int32_t)idx * 2u); /* 0x081042 */

    r->d[0] = (uint32_t)(int32_t)(int16_t)e0 << 8; /* 0x081046 ext.l d0 ; 0x08104A asl.l #8 */
    r->d[1] = ((uint32_t)(int32_t)(int16_t)e1 << 8) + rd32(m, a4 + 0xCu);
                                                   /* 0x081048..0x08104E */
    r->d[2] = rd32(m, a4 + 0x10u);                 /* 0x081052 move.l $10(a4),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | e3;        /* 0x081042 move.w ... ,d3 */
    r->d[4] = (uint32_t)rd16(m, a4 + 0x46u) << 16; /* 0x081056..0x08105C move.w $46(a4),d4 ; swap d4 */

    push_long(m, r, 0x081064u);                    /* 0x08105E jsr $3a606.l */
    if (h3A606(m, r)) {                            /* 0x081064 beq 0x8107A */
        uint32_t a1 = r->a[1];
        wr32(m, a1 + 0x18u, 0u);                   /* 0x081066 clr.l $18(a1) */
        wr32(m, a1 + 0x1Cu, 0x00000100u);          /* 0x08106A move.l #$100,$1c(a1) */
        wr32(m, a1 + 0x20u, 0xFFFFFD00u);          /* 0x081072 move.l #$fffffd00,$20(a1) */
    }
    r->a[7] += 4u;                                 /* 0x08107A rts */
    return 0;
}
