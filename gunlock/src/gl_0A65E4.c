/* ROM 0x0A65E4: update object coordinates/parameters from a table and call animation routine */
#include "gl_auto.h"

int Gl_0A65E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    r->a[7] = sp - 40u;                            /* 0x0A65E4 movem.l */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d4);
    wr32(m, r->a[7] + 20u, d5);
    wr32(m, r->a[7] + 24u, d6);
    wr32(m, r->a[7] + 28u, a0);
    wr32(m, r->a[7] + 32u, a1);
    wr32(m, r->a[7] + 36u, a2);

    r->a[0] = 0x000C6F34u;                       /* 0x0A65E8 lea.l */
    r->a[3] = 0x000A6CCCu;                       /* 0x0A65EE lea.l */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0135u; /* 0x0A65F4 move.w */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0120u; /* 0x0A65F8 move.w */
    wr16(m, r->a[2] - 0x2Cu, 0u);                /* 0x0A65FC move.w */
    wr16(m, r->a[2] - 0x2Eu, 0u);                /* 0x0A6602 move.w */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, r->a[2] - 0x0Cu); /* 0x0A6608 move.w */

    do {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[2] - 0x2Cu); /* 0x0A660C */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[2] - 0x2Eu); /* 0x0A6610 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)(r->d[0] & 0xFFFF) + (int16_t)rd16(m, r->a[3]));
        r->a[3] += 2;                             /* 0x0A6614 add.w (a3)+ */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((int16_t)(r->d[1] & 0xFFFF) + (int16_t)rd16(m, r->a[3]));
        r->a[3] += 2;                             /* 0x0A6616 add.w (a3)+ */
        wr16(m, r->a[2] - 0x2Cu, r->d[0] & 0xFFFF); /* 0x0A6618 move.w */
        wr16(m, r->a[2] - 0x2Eu, r->d[1] & 0xFFFF); /* 0x0A661C move.w */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)(r->d[0] & 0xFFFF) + (int16_t)rd16(m, r->a[2] - 0x04)); /* 0x0A6620 add.w */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((int16_t)(r->d[1] & 0xFFFF) + (int16_t)rd16(m, r->a[2] - 0x08)); /* 0x0A6624 add.w */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[3]);
        r->a[3] += 2;                             /* 0x0A6628 move.w (a3)+ */
        push_long(m, r, 0x0A6630u);               /* 0x0A662A jsr */
        Gl_02EC78(m, r);
    } while ((int16_t)(--r->d[6]) >= 0);          /* 0x0A6630 dbra */

    wr32(m, r->a[2] - 0x0Cu, rd32(m, r->a[2] - 0x0Cu) + 0x2001u); /* 0x0A6634 addi.l */

    r->d[0] = rd32(m, r->a[7] + 0u);              /* 0x0A663C movem.l */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->a[0] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 32u);
    r->a[2] = rd32(m, r->a[7] + 36u);
    r->a[7] = sp + 4u;                            /* 0x0A6640 rts */
    return 0;
}
