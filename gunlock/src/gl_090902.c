/* ROM 0x090902: Spawn the two flanking child objects and set their parent pointer. */
#include "gl_auto.h"

/* ROM 0x03A3B8: pop one free object slot (entry 0 in the 0x180-byte table at
 * 0x414208 upwards, or 0x418A08 downwards depending on the toggled flag byte at
 * A5+0x6209) and initialise it for type D3; returns the slot in A1 (0 = full). */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A3B8 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);        /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                       /* 0x03A3DE lea $418a08.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A3E4 move.w #$2f, d7 */
        do {
            a1 -= 0x180u;                       /* 0x03A3E8 lea -$180(a1), a1 */
            if (rd16(m, a1) == 0u) {            /* 0x03A3EC tst.w (a1) */
                found = 1;                      /* 0x03A3EE beq.b $3a3fc */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A3F0 dbra d7, $3a3e8 */
    } else {
        a1 = 0x00414208u;                       /* 0x03A3C0 lea $414208.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A3C6 move.w #$2f, d7 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A3CA tst.w (a1) */
                found = 1;                      /* 0x03A3CC beq.b $3a3fc */
                break;
            }
            a1 += 0x180u;                       /* 0x03A3CE lea $180(a1), a1 */
        } while (--d7 != 0xFFFFu);              /* 0x03A3D2 dbra d7, $3a3ca */
    }

    if (found) {                                /* 0x03A3FC */
        wr16(m, a1, d3);                        /* 0x03A3FC move.w d3, (a1) */
        /* 0x03A3FE move.l $ec4c(pc, d3.w*4), 4(a1): table 0x3904C + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A406 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 move.w #$7ff, $26(a1) */
    } else {
        a1 = 0u;                                /* 0x03A3D8 / 0x03A3F6 suba.l a1, a1 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 8u;                              /* pop d7, then the rts pops the return address */
    r->a[1] = a1;
}

int Gl_090902(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 8u);                          /* 0x090902 movem.l */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] -= 0x1E00u;                                  /* 0x090908 subi.l */
    r->d[1] += 0x2800u;                                  /* 0x09090E addi.l */
    r->d[2] -= 0x100u;                                   /* 0x090914 subi.l */
    r->d[3] = set_word(r->d[3], 0x62u);                   /* 0x09091A move.w */
    r->d[4] = 0x01500000u;                               /* 0x09091E move.l */
    push_long(m, r, 0x09092Au);                          /* 0x090924 jsr */
    sGl_03A3B8(m, r);
    if (r->a[1] == 0u)                                   /* 0x09092A beq */
        goto done;
    wr32(m, r->a[1] + 0x60u, a4);                         /* 0x09092E move.l */

    r->d[0] = rd32(m, a4 + 8u);                          /* 0x090932 movem.l */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0x1E00u;                                  /* 0x090938 addi.l */
    r->d[1] += 0x2800u;                                  /* 0x09093E addi.l */
    r->d[2] -= 0x100u;                                   /* 0x090944 subi.l */
    r->d[3] = set_word(r->d[3], 0x62u);                   /* 0x09094A move.w */
    r->d[4] = 0x01300000u;                               /* 0x09094E move.l */
    push_long(m, r, 0x09095Au);                          /* 0x090954 jsr */
    sGl_03A3B8(m, r);
    if (r->a[1] != 0u)                                   /* 0x09095A beq */
        wr32(m, r->a[1] + 0x60u, a4);                     /* 0x09095E move.l */

done:
    r->a[7] += 4u;                                       /* 0x090962 rts */
    return 0;
}
