/* ROM 0x06403E: the two 6-layer curtains of the A4 object. Both loops walk D6 =
 * 0..5 (D5 = the old value), set A4+0xB8 = A4+0x10 - (0x2800/6)*D6, A4+0xBC =
 * 0x00B0, A4+0xBE = D5, and call 0x029BD8 with the 0x0C2C3E stream; when D6 == 1
 * they also draw the sprite through 0x02BC88 (D2 = A4+0xB8, D3 = A4+0xBC, D5 =
 * A4+0xBE). The first loop is at X = A4+8 - 0x3D00, the second at A4+8 + 0x3D00
 * (where a negative A4+0xB8 is clamped to 0). Finally 0x064206 runs the sparks.
 * D6/D7 are saved around every call.
 */
#include "gl_auto.h"

int Gl_06403E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w;

    r->d[7] = 0x00000005u;                          /* 0x06403E moveq #$5,d7 */
    r->d[6] = 0x00000000u;                          /* 0x064040 moveq #$0,d6 */

    for (;;) {
        /* 0x064042 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x064042 move.w d6,d5 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint16_t)((r->d[6] & 0xFFFFu) + 1u);  /* 0x064044 addq.w #$1,d6 */
        r->d[0] = rd32(m, a4 + 0x0008u) + 0xFFFFC300u;   /* 0x064046 movem..0x06404A addi.l #$ffffc300 */
        r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;   /* 0x064050..0x064054 */
        r->d[2] = rd32(m, a4 + 0x0010u);                 /* 0x06405A move.l $10(a4),d2 */
        r->d[3] = 0x00002800u;                           /* 0x06405E move.l #$2800,d3 */
        {
            uint32_t q = r->d[3] / 6u;                   /* 0x064064 divu.w #$6,d3 */
            uint32_t rm = r->d[3] % 6u;
            if (q <= 0xFFFFu) {
                r->d[3] = (rm << 16) | q;
            }
        }
        r->d[3] &= 0x0000FFFFu;                          /* 0x064068 andi.l #$ffff,d3 */
        r->d[3] = (r->d[3] & 0xFFFFu) * (r->d[6] & 0xFFFFu); /* 0x06406E mulu.w d6,d3 */
        r->d[2] -= r->d[3];                              /* 0x064070 sub.l d3,d2 */
        wr32(m, a4 + 0x00B8u, r->d[2]);                  /* 0x064072 move.l d2,$b8(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00B0u;     /* 0x064076 move.w #$b0,d3 */
        wr16(m, a4 + 0x00BCu, (uint16_t)r->d[3]);        /* 0x06407A move.w d3,$bc(a4) */
        wr16(m, a4 + 0x00BEu, (uint16_t)r->d[5]);        /* 0x06407E move.w d5,$be(a4) */
        r->a[0] = 0x000C2C3Eu;                           /* 0x064082 lea $c2c3e.l,a0 */

        r->a[7] = sp - 8u;                               /* 0x064088 movem.l d6-d7,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[6]);
        wr32(m, r->a[7] + 4u, r->d[7]);
        push_long(m, r, 0x00064092u);                    /* 0x06408C jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) {
            return -1;
        }
        r->d[6] = rd32(m, r->a[7] + 0u);                 /* 0x064092 movem.l (a7)+,d6-d7 */
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        if ((r->d[6] & 0xFFFFu) == 1u) {                 /* 0x064096 cmpi.w #$1,d6 ; 0x06409A bne */
            r->d[0] = rd32(m, a4 + 0x0008u) + 0xFFFFC300u; /* 0x06409C..0x0640A0 */
            r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u; /* 0x0640A6..0x0640AA */
            r->d[2] = rd32(m, a4 + 0x00B8u);             /* 0x0640B0 move.l $b8(a4),d2 */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x00BCu); /* 0x0640B4 */
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x00BEu); /* 0x0640B8 */
            r->a[0] = 0x000C2C3Eu;                       /* 0x0640BC lea $c2c3e.l,a0 */
            r->a[7] = sp - 8u;                           /* 0x0640C2 movem.l d6-d7,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[6]);
            wr32(m, r->a[7] + 4u, r->d[7]);
            push_long(m, r, 0x000640CCu);                /* 0x0640C6 jsr $2bc88.l */
            if (Gl_02BC88(m, r) < 0) {
                return -1;
            }
            r->d[6] = rd32(m, r->a[7] + 0u);             /* 0x0640CC movem.l (a7)+,d6-d7 */
            r->d[7] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
        /* 0x0640D0 dbra d7,$64042 */
        w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            break;
        }
    }

    r->d[7] = 0x00000005u;                          /* 0x0640D4 moveq #$5,d7 */
    r->d[6] = 0x00000000u;                          /* 0x0640D6 moveq #$0,d6 */
    for (;;) {
        /* 0x0640D8 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x0640D8 move.w d6,d5 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint16_t)((r->d[6] & 0xFFFFu) + 1u);  /* 0x0640DA addq.w #$1,d6 */
        r->d[0] = rd32(m, a4 + 0x0008u) + 0x00003D00u;   /* 0x0640DC..0x0640E0 addi.l #$3d00,d0 */
        r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;   /* 0x0640E6..0x0640EA */
        r->d[2] = rd32(m, a4 + 0x0010u);                 /* 0x0640F0 move.l $10(a4),d2 */
        r->d[3] = 0x00002800u;                           /* 0x0640F4 move.l #$2800,d3 */
        {
            uint32_t q = r->d[3] / 6u;                   /* 0x0640FA divu.w #$6,d3 */
            uint32_t rm = r->d[3] % 6u;
            if (q <= 0xFFFFu) {
                r->d[3] = (rm << 16) | q;
            }
        }
        r->d[3] &= 0x0000FFFFu;                          /* 0x0640FE andi.l #$ffff,d3 */
        r->d[3] = (r->d[3] & 0xFFFFu) * (r->d[6] & 0xFFFFu); /* 0x064104 mulu.w d6,d3 */
        r->d[2] -= r->d[3];                              /* 0x064106 sub.l d3,d2 */
        wr32(m, a4 + 0x00B8u, r->d[2]);                  /* 0x064108 move.l d2,$b8(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00B0u;     /* 0x06410C move.w #$b0,d3 */
        wr16(m, a4 + 0x00BCu, (uint16_t)r->d[3]);        /* 0x064110 move.w d3,$bc(a4) */
        wr16(m, a4 + 0x00BEu, (uint16_t)r->d[5]);        /* 0x064114 move.w d5,$be(a4) */
        r->a[0] = 0x000C2C3Eu;                           /* 0x064118 lea $c2c3e.l,a0 */

        r->a[7] = sp - 8u;                               /* 0x06411E movem.l d6-d7,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[6]);
        wr32(m, r->a[7] + 4u, r->d[7]);
        push_long(m, r, 0x00064128u);                    /* 0x064122 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) {
            return -1;
        }
        r->d[6] = rd32(m, r->a[7] + 0u);                 /* 0x064128 movem.l (a7)+,d6-d7 */
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        if ((r->d[6] & 0xFFFFu) == 1u) {                 /* 0x06412C cmpi.w #$1,d6 ; 0x064130 bne */
            r->d[0] = rd32(m, a4 + 0x0008u) + 0x00003D00u; /* 0x064132..0x064136 */
            r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u; /* 0x06413C..0x064140 */
            r->d[2] = rd32(m, a4 + 0x00B8u);             /* 0x064146 move.l $b8(a4),d2 */
            if ((r->d[2] & 0x80000000u) != 0u) {         /* 0x06414A bpl.b $6414e (N = bit 31) */
                r->d[2] = 0x00000000u;                   /* 0x06414C moveq #$0,d2 */
            }
            r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x00BCu); /* 0x06414E */
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x00BEu); /* 0x064152 */
            r->a[0] = 0x000C2C3Eu;                       /* 0x064156 lea $c2c3e.l,a0 */
            r->a[7] = sp - 8u;                           /* 0x06415C movem.l d6-d7,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[6]);
            wr32(m, r->a[7] + 4u, r->d[7]);
            push_long(m, r, 0x00064166u);                /* 0x064160 jsr $2bc88.l */
            if (Gl_02BC88(m, r) < 0) {
                return -1;
            }
            r->d[6] = rd32(m, r->a[7] + 0u);             /* 0x064166 movem.l (a7)+,d6-d7 */
            r->d[7] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
        /* 0x06416A dbra d7,$640d8 */
        w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, 0x00064172u);                   /* 0x06416E jsr $64206(pc) */
    if (Gl_064206(m, r) < 0) {
        return -1;
    }
    r->a[7] = sp + 4u;                              /* 0x064172 rts */
    return 0;
}
