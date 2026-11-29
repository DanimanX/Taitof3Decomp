/* ROM 0x003574: queue sound command 0x68C (channel, note, count=1, volume) into
 * the sound DPRAM ring at 0xC00000, but only when the request byte of the
 * descriptor's slot at 0x401E8F is non-zero and still holds that descriptor's
 * compare byte; finally advances the ring write pointer at 0xC00480. */
#include "ea_auto.h"

int Ea_003574(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t w;
    uint32_t a2p;

    /* 0x003574 movem.l d0-d1/a0-a2, -(a7) */
    r->a[7] = sp0 - 20u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, a0);
    wr32(m, r->a[7] + 12u, a1);
    wr32(m, r->a[7] + 16u, a2);

    /* 0x003578 move.w $18(a7), d0 : descriptor index */
    w = rd16(m, sp0 + 4u);

    /* 0x00357C movea.l -$7eb4(a5), a0 ; 0x003580 movea.l (a0, d0.w*4), a0 ;
     * 0x003584 adda.w #$1, a0 */
    a0 = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, a0 + 4u * (uint32_t)(int32_t)(int16_t)w);
    a0 += 1u;

    /* 0x003588 moveq #$0, d0 ; 0x00358A move.b (a0), d0 ;
     * 0x00358C subi.w #$1, d0 ; 0x003590 asl.w #$3, d0 ;
     * 0x003592 add.b $2(a0), d0 -> slot = ((type-1)<<3) + sub */
    d0 = 0u;                                       /* moveq: whole register */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a0);
    w = (uint16_t)((uint16_t)d0 - 1u);             /* subi.w #$1 */
    w = (uint16_t)(w << 3);                        /* asl.w #$3 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u));

    /* 0x003596 move.b $9e8f(a5, d0.w), d0 : signed d16, so 0x401E8F + slot */
    {
        uint32_t off = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        uint8_t req = rd8(m, a5 - 0x6171u + off);
        d0 = (d0 & 0xFFFFFF00u) | (uint32_t)req;
        if (req != 0u) {                           /* 0x00359C beq.b $35d0 */
            /* 0x00359E cmp.b $5(a0), d0 ; 0x0035A2 bne.b $35d0 */
            if (req == rd8(m, a0 + 5u)) {
                /* 0x0035A4 lea.l $c00000.l, a1 ;
                 * 0x0035AA move.w $480(a1), d1 ; 0x0035AE lsr.w #$1, d1 */
                a1 = 0xC00000u;
                r->a[1] = a1;
                d1 = (d1 & 0xFFFF0000u) | (uint32_t)(rd16(m, a1 + 0x480u) >> 1);
                r->d[1] = d1;  /* the callee reads D1 as the ring index */

                /* 0x0035B0..0x0035C2: stage the 6-byte request at A5-0x7E2C */
                a2 = a5 - 0x7E2Cu;
                r->a[2] = a2;
                a2p = a2;
                wr16(m, a2p, 0x068Cu); a2p += 2u;  /* 0x0035B4 */
                wr8(m, a2p, rd8(m, a0)); a2p += 1u; /* 0x0035B8 */
                wr8(m, a2p, rd8(m, a0 + 2u)); a2p += 1u; /* 0x0035BA */
                wr8(m, a2p, 0x01u); a2p += 1u;     /* 0x0035BE */
                wr8(m, a2p, rd8(m, sp0 + 7u));     /* 0x0035C2 $1b(a7) */

                /* 0x0035C6 bsr.w $2e8c : copy the block into DPRAM at A1+D1 */
                push_long(m, r, 0x0035CAu);
                Ea_002E8C(m, r);

                /* 0x0035CA add.w d1, d1 ; 0x0035CC move.w d1, $480(a1) */
                w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)w;
                wr16(m, a1 + 0x480u, w);
            }
        }
    }

    /* 0x0035D0 movem.l (a7)+, d0-d1/a0-a2 ; 0x0035D4 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp0 + 4u;
    return 0;
}
