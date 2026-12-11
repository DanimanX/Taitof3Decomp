/* ROM 0x0732E0: allocate an object slot via 0x03A3B8 (type 0x0B) and attach parent A0 and ROM handler from 0x073300[D0.w]. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate slot (stride 0x180 in 0x414208/0x418A08), initialize from 0x03904C[D3.w] and D0-D2/D4. */
static int s03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    int found = 0;
    unsigned i;

    push_long(m, r, r->d[7]);                  /* 0x03A3B8 move.l d7, -(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);         /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                    /* 0x03A3BE bmi.b $3a3de (no capture reaches it yet, not counted) */
        a1 = 0x00418A08u;                       /* 0x03A3DE (no capture reaches it yet, not counted) */
        for (i = 0u; i <= 0x2Fu; i++) {
            a1 -= 0x0180u;
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
        }
    } else {
        a1 = 0x00414208u;                       /* 0x03A3C0 lea.l $414208.l, a1 */
        for (i = 0u; i <= 0x2Fu; i++) {         /* 0x03A3C6 move.w #$2f, d7 */
            if (rd16(m, a1) == 0u) {            /* 0x03A3CA tst.w (a1) */
                found = 1;
                break;
            }
            a1 += 0x0180u;                      /* 0x03A3CE lea.l $180(a1), a1 */
        }
    }

    if (found) {
        wr16(m, a1, (uint16_t)r->d[3]);         /* 0x03A3FC move.w d3, (a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A406 movem.l d0-d2, $8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 move.w #$7ff, $26(a1) */
    } else {
        a1 = 0u;                                /* 0x03A3D8/0x03A3F6 (no capture reaches it yet, not counted) */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x03A42C rts */
    return 0;
}

int Gl_0732E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    r->d[7] = r->d[0];                          /* 0x0732E0 move.l d0, d7 */
    /* 0x0732E2  movem.l (a0), d0-d2 */
    r->d[0] = rd32(m, a0 + 0u);
    r->d[1] = rd32(m, a0 + 4u);
    r->d[2] = rd32(m, a0 + 8u);
    r->d[3] = 0x0000000Bu;                      /* 0x0732E6 moveq #$b, d3 */

    push_long(m, r, 0x0732EEu);                 /* 0x0732E8 jsr $3a3b8.l */
    s03A3B8(m, r);

    if (r->a[1] != 0u) {                        /* 0x0732EE beq.b $732fe */
        wr32(m, r->a[1] + 0x60u, a0);           /* 0x0732F0 move.l a0, $60(a1) */
        /* 0x0732F4  movea.l $73300(pc, d7.w*4), a0 ; 0x0732F8 nop */
        a0 = rd32(m, 0x00073300u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u);
        r->a[0] = a0;
        wr32(m, r->a[1] + 0x64u, a0);           /* 0x0732FA move.l a0, $64(a1) */
    }

    r->a[7] += 4u;                              /* 0x0732FE rts */
    return 0;
}
