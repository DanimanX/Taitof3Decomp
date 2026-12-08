/* ROM 0x03A312: sprite-slot dispatcher: scale D0/D1/D2 by 256, take the 32-bit
 * handler index from the high word of D3 through the long table at ROM 0x3A32A
 * and jump to it. The reached handler (index 4, 0x03A590) allocates a 0x80-byte
 * slot in bank 0x41BA08/0x41C608 and fills it. */
#include "gl_auto.h"
/* ROM 0x03A3B8: allocate a free 0x180-byte slot in sprite bank 0x414208
 * (0x30 slots, upward) or 0x418A08 (downward), chosen by flipping the flag
 * A5+0x6209; fill it from D3/D4/D0-D2 and the state table at ROM 0x3904C.
 * Leaves A1 = the slot (0 when the bank is full); D7 is preserved. */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                               /* 0x03A3DE lea.l $418a08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                               /* 0x03A3E8 lea.l -$180(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A3EC tst.w (a1) */
                break;
            if (i == 0x2Fu) {                           /* 0x03A3F0 dbra d7,$3a3e8 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3F6 suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 lea.l $414208.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A3CA tst.w (a1) */
                break;
            a1 += 0x180u;                               /* 0x03A3CE lea.l $180(a1),a1 */
            r->a[1] = a1;
            if (i == 0x2Fu) {                           /* 0x03A3D2 dbra d7,$3a3ca */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3D8 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        /* 0x03A3FC move.w d3,(a1) ; move.l $ec4c(a16,d3.w*4),$4(a1) */
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A42C rts */
}

/* ROM 0x03A590: allocate one of the 0x18 slots of bank 0x41BA08 (upward) or
 * 0x41C608 (downward), bank chosen by flipping A5+0x620C; copy D0-D2 into
 * A1+8.. and D4 into A1+0x40, state function from the ROM 0x39474 table. */
static void sub_03A590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A590 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x620Cu);                 /* 0x03A592 not.b $620c(a5) */
    wr8(m, a5 + 0x620Cu, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A596 bmi.b $3a5b6 */
        a1 = 0x0041C608u;                               /* 0x03A5B6 lea.l $41c608.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A5BC move.w #$17,d7 */
            a1 -= 0x80u;                                /* 0x03A5C0 lea.l -$80(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A5C4 tst.w (a1) */
                break;
            if (i == 0x17u) {                           /* 0x03A5C8 dbra d7,$3a5c0 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A5CE suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x0041BA08u;                               /* 0x03A598 lea.l $41ba08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A59E move.w #$17,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A5A2 tst.w (a1) */
                break;
            a1 += 0x80u;                                /* 0x03A5A6 lea.l $80(a1),a1 */
            r->a[1] = a1;
            if (i == 0x17u) {                           /* 0x03A5AA dbra d7,$3a5a2 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A5B0 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        /* 0x03A5D4 move.w d3,(a1) ; move.l $ee9c(a16,d3.w*4),$4(a1) */
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u,
             rd32(m, 0x00039474u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A5DE movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A5E4 move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A5E8 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A5EC clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A5F0 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A5F4 move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A5FA move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A600 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A604 rts */
}

int Gl_03A312(const f3mem_t *m, f3regs_t *r)
{
    int16_t index;
    uint32_t target;

    /* 0x03A312 ext.l d0 ; asl.l #$8,d0 (same for d1 and d2) */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] << 8);
    r->d[1] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[1] << 8);
    r->d[2] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] << 8);

    /* 0x03A31E swap d3 ; 0x03A320 movea.l $3a32a(pc,d3.w*4),a1 */
    index = (int16_t)(uint16_t)(r->d[3] >> 16);
    target = rd32(m, 0x0003A32Au + (uint32_t)(int32_t)index * 4u);
    r->a[1] = target;                                   /* 0x03A324 nop ; 0x03A326 swap d3 */

    switch (target) {                                   /* 0x03A328 jmp (a1) */
    case 0x0003A3B8u:
        sub_03A3B8(m, r);
        return 0;
    case 0x0003A590u:
        sub_03A590(m, r);
        return 0;
    default:
        return -1; /* other handlers (0x3A42E/0x3A4A4/0x3A51A/0x3A606): no capture reaches them */
    }
}
