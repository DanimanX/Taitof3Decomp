/* ROM 0x080C7A: check directional sequence step without updating A5-0x444 (advances expected next direction in A5-0x446: 8->2->4->1->8, incrementing or clearing A5-0x448). */
#include "pb_auto.h"

int Pb_080C7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 - 0x0460u);            /* 0x080C7A movea.l -$460(a5),a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);            /* 0x080C7E movea.l -$45c(a5),a1 */
    uint8_t b;
    uint16_t d0w, d1w, next_dir;

    r->a[0] = a0;
    r->a[1] = a1;
    b = rd8(m, a1);                                 /* 0x080C82 move.b (a1),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x080C84 bne.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                  /* 0x080B24..0x080B28 clr.w -$448(a5) ; rts */
        r->a[7] = sp + 4u;
        return 0;
    }
    d0w = (uint16_t)(rd8(m, a0) & 0x0Fu);           /* 0x080C88..0x080C8A move.b (a0),d0 ; andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                                /* 0x080C8E beq.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                  /* 0x080B24..0x080B28 clr.w -$448(a5) ; rts */
        r->a[7] = sp + 4u;
        return 0;
    }
    d1w = (uint16_t)(rd16(m, a5 - 0x0444u) & d0w);  /* 0x080C92..0x080C96 move.w -$444(a5),d1 ; and.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0u) {                                /* 0x080C98 bne.b $80ce6 */
        r->a[7] = sp + 4u;                          /* 0x080CE6 rts */
        return 0;
    }
    if (d0w != rd16(m, a5 - 0x0446u)) {             /* 0x080C9A..0x080C9E cmp.w -$446(a5),d0 ; bne.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                  /* 0x080B24..0x080B28 clr.w -$448(a5) ; rts */
        r->a[7] = sp + 4u;
        return 0;
    }
    if (d0w == 8u) {                                /* 0x080CA2..0x080CA6 cmpi.w #$8,d0 ; bne.b $80cb2 */
        next_dir = 2u;                              /* 0x080CA8..0x080CAE move.w #$2,-$446(a5) ; bra.w $80b2a */
    } else if (d0w == 4u) {                         /* 0x080CB2..0x080CB6 cmpi.w #$4,d0 ; bne.b $80cc2 */
        next_dir = 1u;                              /* 0x080CB8..0x080CBE move.w #$1,-$446(a5) ; bra.w $80b2a */
    } else if (d0w == 1u) {                         /* 0x080CC2..0x080CC6 cmpi.w #$1,d0 ; bne.b $80cd2 */
        next_dir = 8u;                              /* 0x080CC8..0x080CCE move.w #$8,-$446(a5) ; bra.w $80b2a */
    } else if (d0w == 2u) {                         /* 0x080CD2..0x080CD6 cmpi.w #$2,d0 ; bne.b $80ce2 */
        next_dir = 4u;                              /* 0x080CD8..0x080CDE move.w #$4,-$446(a5) ; bra.w $80b2a */
    } else {                                        /* 0x080CE2 bra.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                  /* 0x080B24..0x080B28 clr.w -$448(a5) ; rts */
        r->a[7] = sp + 4u;
        return 0;
    }
    wr16(m, a5 - 0x0446u, next_dir);
    wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080B2A..0x080B2E addq.w #$1,-$448(a5) ; rts */
    r->a[7] = sp + 4u;
    return 0;
}
