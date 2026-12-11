/* ROM 0x095176: for each of the 12 0x1E-byte effect records at A4+0xA0, queue
 * a sprite: record type 1..3 use the perspective scaler Gl_029B76 (tile index
 * stepped by the type's height bands, 0x2E when the life word A3+0x1A hits 0),
 * record type 4 uses the staged spawn Gl_029FF2. Finally bumps the band
 * selector A4+0x8C. */
#include "gl_auto.h"

int Gl_095176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0xA0u;                       /* 0x095176 lea.l $a0(a4), a3 */
    uint16_t d7 = 0x000Bu;                          /* 0x09517A move.w #$b, d7 */
    uint16_t d3;

    for (;;) {
        uint16_t type = rd16(m, a3);                /* 0x09517E move.w (a3), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | type;
        if ((int16_t)type <= 0)                     /* 0x095180 ble.w $9520a */
            goto next;

        if (type == 4u) {                           /* 0x095184 cmpi.w #$4, d0 ; beq $951e2 */
            /* 0x0951E2 */
            r->a[0] = 0x000C46A8u;                  /* 0x0951E2 lea.l $c46a8.l, a0 */
            r->d[0] = rd32(m, a3 + 4u);             /* 0x0951E8 movem.l $4(a3), d0-d2 */
            r->d[1] = rd32(m, a3 + 8u);
            r->d[2] = rd32(m, a3 + 0xCu);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 0x18u); /* 0x0951EE */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0024u;             /* 0x0951F2 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a3 + 0x1Cu); /* 0x0951F6 */
            r->d[5] = 0u;                           /* 0x0951FA moveq #$0, d5 */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 2u);     /* 0x0951FC move.b $2(a3), d5 */
            r->d[5] = (r->d[5] & 0xFFFFFF00u)
                      | (uint8_t)(((uint8_t)r->d[5] + 4u));          /* 0x095200 addq.b #$4, d5 */
            r->d[5] = (r->d[5] & 0xFFFFFF00u)
                      | (uint8_t)((uint8_t)r->d[5] >> 3);            /* 0x095202 lsr.b #$3, d5 */
            push_long(m, r, 0x0009520Au);           /* 0x095204 jsr $29ff2.l */
            if (Gl_029FF2(m, r) < 0) return -1;
            goto next;
        }

        /* 0x09518A */
        r->a[0] = 0x000C46A8u;                      /* 0x09518A lea.l $c46a8.l, a0 */
        r->d[0] = rd32(m, a3 + 4u);                 /* 0x095190 movem.l $4(a3), d0-d2 */
        r->d[1] = rd32(m, a3 + 8u);
        r->d[2] = rd32(m, a3 + 0xCu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 0x18u); /* 0x095196 move.w $18(a3), d5 */
        d3 = (uint16_t)(rd16(m, a4 + 0x8Cu) & 1u);  /* 0x09519A..0x09519E move.w $8c(a4), d3 ; andi.w #$1, d3 */
        d3 = (uint16_t)(d3 << 1);                   /* 0x0951A2 lsl.w #$1, d3 */
        d3 = (uint16_t)(d3 + 0x24u);                /* 0x0951A4 addi.w #$24, d3 */
        if ((int16_t)(uint16_t)r->d[5] < 0x6B) {    /* 0x0951A8 cmpi.w #$6b, d5 ; bge $951c0 */
            d3 = (uint16_t)(d3 + 2u);               /* 0x0951AE */
            if ((int16_t)(uint16_t)r->d[5] < 0x47) { /* 0x0951B0 ; bge $951c0 */
                d3 = (uint16_t)(d3 + 2u);           /* 0x0951B6 */
                if ((int16_t)(uint16_t)r->d[5] < 0x23) /* 0x0951B8 ; bge $951c0 */
                    d3 = (uint16_t)(d3 + 2u);       /* 0x0951BE */
            }
        }
        if ((int16_t)rd16(m, a3 + 0x1Au) < 0) {     /* 0x0951C0 tst.w $1a(a3) ; bmi $951d0 */
            /* keep d3 */
        } else {
            uint16_t life = (uint16_t)(rd16(m, a3 + 0x1Au) - 1u);
            wr16(m, a3 + 0x1Au, life);              /* 0x0951C6 subq.w #$1, $1a(a3) */
            if ((int16_t)life >= 0)                 /* 0x0951CA bmi $951d0 */
                d3 = 0x002Eu;                       /* 0x0951CC move.w #$2e, d3 */
        }
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;     /* d3 carried to 0x0951D0 */
        r->d[5] = 0u;                               /* 0x0951D0 moveq #$0, d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 2u);         /* 0x0951D2 move.b $2(a3), d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u)
                  | (uint8_t)(((uint8_t)r->d[5] + 4u));              /* 0x0951D6 addq.b #$4, d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u)
                  | (uint8_t)((uint8_t)r->d[5] >> 3);                /* 0x0951D8 lsr.b #$3, d5 */
        push_long(m, r, 0x000951E0u);               /* 0x0951DA jsr $29b76.l */
        if (Gl_029B76(m, r) < 0) return -1;

next:   /* 0x09520A */
        a3 += 0x1Eu;                                /* 0x09520A adda.w #$1e, a3 */
        d7 = (uint16_t)(d7 - 1u);                   /* 0x09520E dbra d7, $9517e */
        if (d7 == 0xFFFFu)
            break;
    }

    wr16(m, a4 + 0x8Cu, (uint16_t)(rd16(m, a4 + 0x8Cu) + 1u)); /* 0x095212 addq.w #$1, $8c(a4) */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x095216 rts */
    return 0;
}
