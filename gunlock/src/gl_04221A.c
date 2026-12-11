/* ROM 0x04221A: spawn a type-0x2B child object attached to parent A4 with relative offset (D0,D1). */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180 object slot from the 0x414208 / 0x418A08
 * ring, seed it from D0-D2/D4 and the D3 entry-point table at 0x03904C.
 * Returns A1 = slot (0 when full); Z follows tst.l a1. */
static void alloc_obj_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0u;
    uint8_t b;
    uint16_t n;
    int found = 0;

    push_long(m, r, r->d[7]);                       /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);             /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                        /* 0x03A3BE bmi 0x03A3DE */
        a1 = 0x00418A08u;                           /* 0x03A3DE lea.l $418a08.l,a1 */
        n = 0x2Fu;                                  /* 0x03A3E4 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x180u;                           /* 0x03A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3EC tst.w (a1) ; beq */
            if (n == 0u) break;                     /* 0x03A3F0 dbra d7 */
            n--;
        }
    } else {
        a1 = 0x00414208u;                           /* 0x03A3C0 lea.l $414208.l,a1 */
        n = 0x2Fu;                                  /* 0x03A3C6 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3CA tst.w (a1) ; beq */
            if (n == 0u) break;                     /* 0x03A3D2 dbra d7 */
            n--;
            a1 += 0x180u;                           /* 0x03A3CE lea.l $180(a1),a1 */
        }
    }
    r->d[7] = rd32(m, r->a[7]);                     /* 0x03A3D6 / 0x03A3F4 move.l (a7)+,d7 */
    r->a[7] += 4u;
    if (!found) {
        a1 = 0u;                                    /* 0x03A3D8 / 0x03A3F6 suba.l a1,a1 */
    } else {
        wr16(m, a1, (uint16_t)r->d[3]);             /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 8u, r->d[0]);                  /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);               /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                    /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                    /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                    /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);               /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);               /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x03A3DC / 0x03A3FA / 0x03A42C rts */
}

int Gl_04221A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x04221A movem.l d0-d4/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x04221E move.b -$34ef(a5),d2 ; andi.b #$3,d2 ; beq.b $42260 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a5 - 0x34EFu) & 0x03u);
    if ((uint8_t)r->d[2] != 0u) {
        r->d[2] = 0u;                               /* 0x042228 clr.l d2 */
        r->d[3] = set_word(r->d[3], 0x002Bu);       /* 0x04222A move.w #$2b,d3 */
        if ((int32_t)r->d[4] >= 0) {                /* 0x04222E tst.l d4 ; bmi.b $4223e */
            r->d[4] &= 0x00FFFFFFu;                 /* 0x042232 andi.l #$ffffff,d4 */
            r->d[4] += 0x01000000u;                 /* 0x042238 addi.l #$1000000,d4 */
        }
        push_long(m, r, 0x00042244u);               /* 0x04223E jsr $3a3b8.l */
        alloc_obj_03A3B8(m, r);
        if (r->a[1] != 0u) {                        /* 0x042244 beq.b $42260 */
            uint32_t a1 = r->a[1];
            wr32(m, a1 + 0x60u, a4);                /* 0x042246 move.l a4,$60(a1) */
            r->d[0] -= rd32(m, a4 + 0x08u);         /* 0x04224A sub.l $8(a4),d0 */
            r->d[1] -= rd32(m, a4 + 0x0Cu);         /* 0x04224E sub.l $c(a4),d1 */
            r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8); /* 0x042252 asr.l #$8,d0 */
            r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8); /* 0x042254 asr.l #$8,d1 */
            wr16(m, a1 + 0x64u, (uint16_t)r->d[0]); /* 0x042256 move.w d0,$64(a1) */
            wr16(m, a1 + 0x66u, (uint16_t)r->d[1]); /* 0x04225A move.w d1,$66(a1) */
            r->d[0] = 1u;                           /* 0x04225E moveq #$1,d0 */
        }
    }

    /* 0x042260 movem.l (a7)+,d0-d4/a1 */
    r->d[0] = rd32(m, r->a[7]);       r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);       r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);       r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);       r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);       r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);       r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x042264 rts */
    return 0;
}
