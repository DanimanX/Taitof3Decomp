/* ROM 0x0903F8: allocate the two "sub-parts" (sprite records) of an object from
 * A4: left part at D0-0x2800, right part at D0+0x2800, both at D1-0x2800. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate one sprite record of type D3.w in the 0x30-slot
 * sprite list (0x414208 down / 0x418A08 up), store X/Y/Z (D0-D2), attributes
 * D4; returns the record in A1 (0 when the list is full). */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t t;

    push_long(m, r, r->d[7]);                  /* 0x03A3B8 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x6209u);        /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, t);
    if (t & 0x80u) {                           /* 0x03A3BE bmi $3a3de */
        a1 = 0x00418A08u;                      /* 0x03A3DE lea $418a08.l,a1 */
        for (d7 = 0x2Fu; ; d7--) {             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                      /* 0x03A3E8 lea -$180(a1),a1 */
            if (rd16(m, a1) == 0u) break;      /* 0x03A3EC tst.w (a1) ; 0x03A3EE beq */
            if (d7 == 0u) break;               /* 0x03A3F0 dbra d7 */
        }
        if (d7 == 0u && rd16(m, a1) != 0u) {   /* 0x03A3F4 list full (no capture reaches it yet, not counted) */
            r->d[7] = rd32(m, r->a[7]);        /* 0x03A3F4 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                      /* 0x03A3F6 suba.l a1,a1 */
            r->a[7] += 4u;                     /* 0x03A3FA rts */
            return 0;
        }
    } else {
        a1 = 0x00414208u;                      /* 0x03A3C0 lea $414208.l,a1 */
        for (d7 = 0x2Fu; ; d7--) {             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u) break;      /* 0x03A3CA tst.w (a1) ; 0x03A3CC beq */
            a1 += 0x180u;                      /* 0x03A3CE lea $180(a1),a1 */
            if (d7 == 0u) break;               /* 0x03A3D2 dbra d7 */
        }
        if (d7 == 0u && rd16(m, a1) != 0u) {   /* 0x03A3D6 list full (no capture reaches it yet, not counted) */
            r->d[7] = rd32(m, r->a[7]);        /* 0x03A3D6 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                      /* 0x03A3D8 suba.l a1,a1 */
            r->a[7] += 4u;                     /* 0x03A3DC rts */
            return 0;
        }
    }

    wr16(m, a1, (uint16_t)r->d[3]);            /* 0x03A3FC move.w d3,(a1) */
    /* 0x03A3FE move.l $ec4c(pc,d3.w*4),$4(a1): base 0x03A400, tab 0x03904C */
    wr32(m, a1 + 4u, rd32(m, 0x03904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    wr32(m, a1 + 8u, r->d[0]);                 /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);              /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                   /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                   /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                   /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);              /* 0x03A41C move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);              /* 0x03A422 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                              /* 0x03A42A tst.l a1 */
    r->a[7] += 4u;                             /* 0x03A42C rts */
    return 0;
}

int Gl_0903F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    r->d[0] = rd32(m, a4 + 0x08u);             /* 0x0903F8 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, r->d[2]);                  /* 0x0903FE movem.l d0-d2,-(a7) */
    push_long(m, r, r->d[1]);                  /* d0 ends at the lowest address */
    push_long(m, r, r->d[0]);
    wr32(m, a4 + 0x168u, 0xFFFFFFFFu);          /* 0x090402 */
    if (rd8(m, a4 + 0x1F2u) != 5u) {           /* 0x09040A cmpi.b #$5,$1f2(a4) */
        d0 = r->d[0] - 0x2800u;                /* 0x090412 subi.l #$2800,d0 */
        d1 = r->d[1] - 0x2800u;                /* 0x090418 subi.l #$2800,d1 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0069u; /* 0x09041E move.w #$69,d3 */
        r->d[4] = 0x00E02000u;                 /* 0x090422 move.l #$e02000,d4 */
        push_long(m, r, 0x0009042Eu);          /* 0x090428 jsr $3a3b8.l */
        sGl_03A3B8(m, r);
        wr32(m, a4 + 0x168u, r->a[1]);         /* 0x09042E move.l a1,$168(a4) */
    }
    wr32(m, a4 + 0x170u, 0xFFFFFFFFu);          /* 0x090432 */
    if (rd8(m, a4 + 0x1F4u) != 5u) {           /* 0x09043A cmpi.b #$5,$1f4(a4) */
        r->d[0] = rd32(m, r->a[7]);            /* 0x090442 movem.l (a7),d0-d2 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[0] += 0x2800u;                    /* 0x090446 addi.l #$2800,d0 */
        r->d[1] -= 0x2800u;                    /* 0x09044C subi.l #$2800,d1 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0069u; /* 0x090452 move.w #$69,d3 */
        r->d[4] = 0x00A02002u;                 /* 0x090456 move.l #$a02002,d4 */
        push_long(m, r, 0x00090462u);          /* 0x09045C jsr $3a3b8.l */
        sGl_03A3B8(m, r);
        wr32(m, a4 + 0x170u, r->a[1]);         /* 0x090462 move.l a1,$170(a4) */
    }
    r->d[0] = rd32(m, r->a[7]);                /* 0x090466 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                             /* 0x09046A rts */
    return 0;
}
