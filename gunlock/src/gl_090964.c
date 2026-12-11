/* ROM 0x090964: spawn one of four directional "sub-parts" (sprite records)
 * of the object at A4, selected by D1.w (1..3, else default); each is placed
 * relative to the object and inherits its own anchor's position. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate one sprite record of type D3.w in the 0x30-slot
 * sprite list (0x414208 up / 0x418A08 down), store X/Y/Z (D0-D2), attributes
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
        a1 = 0x00414208u;                      /* 0x03A3C0 lea $414208.l,a1 (no capture reaches it yet, not counted) */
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

/* 0x0909B6 tail: link the new record to A4 and copy the anchor's position. */
static void link_anchor(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t off)
{
    uint32_t a0;

    wr32(m, a4 + off, r->a[1]);                /* move.l a1,off(a4) */
    wr32(m, r->a[1] + 0x60u, a4);              /* move.l a4,$60(a1) */
    a0 = rd32(m, a4 + 0x14Cu);                 /* movea.l $14c(a4),a0 */
    r->a[0] = a0;
    wr32(m, r->a[1] + 0x70u, a0);              /* move.l a0,$70(a1) */
    r->d[0] = rd32(m, a0 + 0x08u);             /* movem.l $8(a0),d0-d2 */
    r->d[1] = rd32(m, a0 + 0x0Cu);
    r->d[2] = rd32(m, a0 + 0x10u);
    wr32(m, r->a[1] + 0x28u, r->d[0]);         /* movem.l d0-d2,$28(a1) */
    wr32(m, r->a[1] + 0x2Cu, r->d[1]);
    wr32(m, r->a[1] + 0x30u, r->d[2]);
}

int Gl_090964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d1w = (uint16_t)r->d[1];

    if ((rd8(m, a4 + 0x23Fu) >> (unsigned)(r->d[1] & 7u) & 1u) == 0u) {
        r->a[7] += 4u;                         /* 0x090968 beq.w $90a92 (rts) (no capture reaches it yet, not counted) */
        return 0;
    }
    if (d1w == 3u) {                           /* 0x09096C cmpi.w #$3,d1 (no capture reaches it yet, not counted) */
        r->d[0] = rd32(m, a4 + 0x08u);         /* 0x090A56 movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[0] += 0x7440u;                    /* 0x090A5C addi.l #$7440,d0 */
        r->d[1] -= 0x0C80u;                    /* 0x090A62 subi.l #$c80,d1 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x006Eu; /* 0x090A68 move.w #$6e,d3 */
        r->d[4] = 0u;                          /* 0x090A6C moveq #$0,d4 */
        push_long(m, r, 0x00090A74u);          /* 0x090A6E jsr $3a3b8.l */
        sGl_03A3B8(m, r);
        if (r->a[1] != 0u) link_anchor(m, r, a4, 0x148u);
    } else if (d1w == 2u) {                    /* 0x090974 cmpi.w #$2,d1 */
        r->d[0] = rd32(m, a4 + 0x08u);         /* 0x090A18 movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[0] -= 0x7580u;                    /* 0x090A1E subi.l #$7580,d0 */
        r->d[1] -= 0x0C80u;                    /* 0x090A24 subi.l #$c80,d1 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x006Eu; /* 0x090A2A move.w #$6e,d3 */
        r->d[4] = 0u;                          /* 0x090A2E moveq #$0,d4 */
        push_long(m, r, 0x00090A36u);          /* 0x090A30 jsr $3a3b8.l */
        sGl_03A3B8(m, r);
        if (r->a[1] != 0u) link_anchor(m, r, a4, 0x144u);
    } else if (d1w == 1u) {                    /* 0x09097C cmpi.w #$1,d1 (no capture reaches it yet, not counted) */
        r->d[0] = rd32(m, a4 + 0x08u);         /* 0x0909CC move.l $8(a4),d0 */
        r->d[1] = rd32(m, a4 + 0x0Cu);         /* 0x0909D0 move.l $c(a4),d1 */
        r->d[2] = 0u;                          /* 0x0909D4 clr.l d2 */
        r->d[0] -= rd32(m, a4 + 0x78u);        /* 0x0909D6 sub.l $78(a4),d0 */
        r->d[1] += rd32(m, a4 + 0x7Cu);        /* 0x0909DA add.l $7c(a4),d1 */
        r->d[0] -= 0x0D00u;                    /* 0x0909DE subi.l #$d00,d0 */
        r->d[1] -= 0x1700u;                    /* 0x0909E4 addi.l #$ffffe900,d1 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x006Eu; /* 0x0909EA move.w #$6e,d3 */
        r->d[4] = 0u;                          /* 0x0909EE moveq #$0,d4 */
        push_long(m, r, 0x000909F6u);          /* 0x0909F0 jsr $3a3b8.l */
        sGl_03A3B8(m, r);
        if (r->a[1] != 0u) link_anchor(m, r, a4, 0x140u);
    } else {                                   /* 0x090982 default direction (no capture reaches it yet, not counted) */
        r->d[0] = rd32(m, a4 + 0x08u);         /* 0x090982 move.l $8(a4),d0 */
        r->d[1] = rd32(m, a4 + 0x0Cu);         /* 0x090986 move.l $c(a4),d1 */
        r->d[0] += rd32(m, a4 + 0x78u);        /* 0x09098A add.l $78(a4),d0 */
        r->d[1] += rd32(m, a4 + 0x7Cu);        /* 0x09098E add.l $7c(a4),d1 */
        r->d[0] += 0x0D00u;                    /* 0x090992 addi.l #$d00,d0 */
        r->d[1] -= 0x1700u;                    /* 0x090998 addi.l #$ffffe900,d1 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x006Eu; /* 0x09099E move.w #$6e,d3 */
        r->d[4] = 0u;                          /* 0x0909A2 moveq #$0,d4 */
        push_long(m, r, 0x000909AAu);          /* 0x0909A4 jsr $3a3b8.l */
        sGl_03A3B8(m, r);
        if (r->a[1] != 0u) link_anchor(m, r, a4, 0x13Cu);
    }
    r->a[7] += 4u;                             /* 0x090A92 rts */
    return 0;
}
