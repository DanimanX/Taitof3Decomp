/* ROM 0x06CE44: tick two object sub-animations and advance the phase counter. */
#include "gl_auto.h"

int Gl_06CE44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v, c;

    /* 0x06CE44 move.w $82(a4),d0 */
    v = rd16(m, a4 + 0x0082u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;

    /* 0x06CE48 andi.w #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(v & 0x0001u);

    /* 0x06CE4C bne.b $6CE76: taken when the low bit is set */
    if ((v & 0x0001u) == 0u) {
        /* 0x06CE4E addq.w #1,$84(a4) */
        c = (uint16_t)(rd16(m, a4 + 0x0084u) + 1u);
        wr16(m, a4 + 0x0084u, c);

        /* 0x06CE52 cmpi.w #5,$84(a4) ; 0x06CE58 bls.b $6CE5E */
        if (c > 5u) {
            wr16(m, a4 + 0x0084u, 0u);            /* 0x06CE5A clr.w $84(a4) */
        }

        /* 0x06CE5E move.w $84(a4),d0 */
        c = rd16(m, a4 + 0x0084u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | c;

        /* 0x06CE62 movea.l $6CEC0(pc,d0.w),a0 ; index *4 */
        r->a[0] = rd32(m, 0x0006CEC0u + ((uint32_t)c << 2));

        /* 0x06CE68 move.w #$4684,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4684u;

        /* 0x06CE6C move.w #$5,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0005u;

        /* 0x06CE70 jsr $2C50.l */
        push_long(m, r, 0x0006CE76u);
        Gl_002C50(m, r);
    }

    /* 0x06CE76 move.w $82(a4),d0 */
    v = rd16(m, a4 + 0x0082u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;

    /* 0x06CE7A andi.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(v & 0x0003u);

    /* 0x06CE7E bne.b $6CEA2: taken when the low two bits are non-zero */
    if ((v & 0x0003u) == 0u) {
        /* 0x06CE80 addq.w #1,$86(a4) ; 0x06CE84 andi.w #$3,$86(a4) */
        c = (uint16_t)((uint16_t)(rd16(m, a4 + 0x0086u) + 1u) & 0x0003u);
        wr16(m, a4 + 0x0086u, c);

        /* 0x06CE8A move.w $86(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | c;

        /* 0x06CE8E movea.l $6CED8(pc,d0.w),a0 ; index *4 */
        r->a[0] = rd32(m, 0x0006CED8u + ((uint32_t)c << 2));

        /* 0x06CE94 move.w #$469C,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x469Cu;

        /* 0x06CE98 move.w #$3,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0003u;

        /* 0x06CE9C jsr $2C50.l */
        push_long(m, r, 0x0006CEA2u);
        Gl_002C50(m, r);
    }

    /* 0x06CEA2 addq.w #1,$82(a4) */
    wr16(m, a4 + 0x0082u, (uint16_t)(rd16(m, a4 + 0x0082u) + 1u));

    /* 0x06CEA6 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
