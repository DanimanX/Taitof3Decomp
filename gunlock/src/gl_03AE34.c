/* ROM 0x03AE34: spawn one object from the queue byte D7 -- the two low bits
 * of bits 8-15 pick one of the four handler pointers at ROM 0x3AE70, the
 * record is allocated by 0x3A3B8 with D3 = 10 from the pool at 0x414208 /
 * 0x418A08, and A4+0x18..0x20 is copied into the new record at A1+0x18. */
#include "gl_auto.h"

/* 0x3A3B8: allocate a 0x180-byte slot (first free of 48 at 0x414208 going
 * up, or at 0x418A08 going down depending on the toggle byte), seed it from
 * D3 and the ROM pointer table at 0x3904C + D3.w*4. Returns 1 (Z=0) if a
 * slot was found, 0 (Z=1) otherwise; D7 is restored either way. */
static int h3A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3], d7 = r->d[7];
    uint32_t a1 = r->a[1], a5 = r->a[5];
    uint8_t t;
    int i, found = 0;

    push_long(m, r, d7);                           /* 0x03A3B8 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x6209u);            /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, t);
    if ((t & 0x80u) != 0u) {                       /* 0x03A3BE bmi 0x3A3DE */
        a1 = 0x418A08u;                            /* 0x03A3DE lea $418a08.l,a1 */
        d7 = 0x2Fu;                                /* 0x03A3E4 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {                 /* 0x03A3E8 lea -$180(a1),a1 */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {               /* 0x03A3EC tst.w (a1) ; beq */
                found = 1;
                break;
            }
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A3F0 dbra */
        }
    } else {
        a1 = 0x414208u;                            /* 0x03A3C0 lea $414208.l,a1 */
        d7 = 0x2Fu;                                /* 0x03A3C6 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            if (rd16(m, a1) == 0u) {               /* 0x03A3CA tst.w (a1) ; beq */
                found = 1;
                break;
            }
            a1 += 0x180u;                          /* 0x03A3CE lea $180(a1),a1 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A3D2 dbra */
        }
    }

    if (found) {
        wr16(m, a1, d3 & 0xFFFFu);                 /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu) * 4u));
                                                   /* 0x03A3FE move.l tbl(pc,d3.w*4),$4(a1) */
        wr32(m, a1 + 8u, r->d[0]);                 /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);              /* 0x03A40C */
        wr32(m, a1 + 0x3Cu, 0u);                   /* 0x03A410 */
        wr16(m, a1 + 0x34u, 0u);                   /* 0x03A414 */
        wr16(m, a1 + 0x3Au, 0u);                   /* 0x03A418 */
        wr16(m, a1 + 0x24u, 0x07FFu);              /* 0x03A41C */
        wr16(m, a1 + 0x26u, 0x07FFu);              /* 0x03A422 */
    }
    d7 = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->d[7] = d7;
    r->a[7] = sp + 4u;                             /* the rts pops the jsr return address */
    if (!found) {
        a1 = 0u;                                   /* 0x03A3D8/0x03A3F6 suba.l a1,a1 */
        r->a[1] = 0u;
        return 0;                                  /* tst.l a1 -> Z=1 */
    }
    r->a[1] = a1;
    return 1;                                      /* tst.l a1 -> Z=0 */
}

int Gl_03AE34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d4 = r->d[4], d7 = r->d[7];
    uint32_t a0;
    int16_t idx;

    r->d[0] = (d0 & 0xFFFF0000u) | (d7 & 0xFFFFu); /* 0x03AE34 move.w d7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((d7 & 0xFFFFu) & 0x000Cu);
                                                   /* 0x03AE36 andi.w #$c,d0 */
    idx = (int16_t)(r->d[0] & 0xFFFFu);
    a0 = rd32(m, 0x3AE70u + (uint32_t)(int32_t)idx);
                                                   /* 0x03AE3A movea.l $3ae70(pc,d0.w),a0 */
    r->a[0] = a0;
    r->d[0] = rd32(m, a4 + 8u);                    /* 0x03AE3E movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[2] = rd32(m, a4 + 16u);
    r->d[3] = 10u;                                 /* 0x03AE44 moveq #$a,d3 */
    d4 = (d4 << 16) | (d4 >> 16);                  /* 0x03AE46 swap d4 */
    d4 = (d4 & 0xFFFFFF00u) | rd8(m, a4 + 0x47u);  /* 0x03AE48 move.b $47(a4),d4 */
    d4 = (d4 << 16) | (d4 >> 16);                  /* 0x03AE4C swap d4 */
    r->d[4] = d4;
    d7 = (d7 >> 8) | (d7 << 24);                   /* 0x03AE4E ror.l #$8,d7 */
    r->d[7] = d7;
    d4 = (d4 & 0xFFFFFF00u) | (d7 & 0xFFu);        /* 0x03AE50 move.b d7,d4 */
    d4 = (d4 & 0xFFFFFF00u) | (d4 & 0x03u);       /* 0x03AE52 andi.b #$3,d4 */
    r->d[4] = d4;

    push_long(m, r, 0x03AE5Cu);                    /* 0x03AE56 jsr $3a3b8.l */
    if (h3A3B8(m, r)) {                            /* 0x03AE5C beq 0x3AE6E */
        r->d[0] = rd32(m, a4 + 0x18u);             /* 0x03AE5E movem.l $18(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[2] = rd32(m, a4 + 0x20u);
        wr32(m, r->a[1] + 0x18u, r->d[0]);         /* 0x03AE64 movem.l d0-d2,$18(a1) */
        wr32(m, r->a[1] + 0x1Cu, r->d[1]);
        wr32(m, r->a[1] + 0x20u, r->d[2]);
        wr32(m, r->a[1] + 0x28u, a0);              /* 0x03AE6A move.l a0,$28(a1) */
    }
    r->a[7] = sp + 4u;                             /* 0x03AE6E rts */
    return 0;
}
