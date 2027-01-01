/* ROM 0x08A10A: poll D-pad scroll and selection buttons, clamp 0x410(A5) to [1, 0x408(A5)]. */
#include "pb_auto.h"

int Pb_08A10A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pad = rd8(m, a5 - 0x06A8u);
    uint8_t btn;
    int32_t d0, d1;

    if ((pad & 0x04u) != 0u) {                      /* 0x08A10A..0x08A110 btst.b #$2, -$6a8(a5) ; beq.w $8a118 */
        wr16(m, a5 - 0x0404u, (uint16_t)(rd16(m, a5 - 0x0404u) - 1u)); /* 0x08A114 subq.w #$1, -$404(a5) */
    }
    if ((pad & 0x08u) != 0u) {                      /* 0x08A118..0x08A11E btst.b #$3, -$6a8(a5) ; beq.w $8a126 */
        wr16(m, a5 - 0x0404u, (uint16_t)(rd16(m, a5 - 0x0404u) + 1u)); /* 0x08A122 addq.w #$1, -$404(a5) */
    }
    if ((pad & 0x01u) != 0u) {                      /* 0x08A126..0x08A12C btst.b #$0, -$6a8(a5) ; beq.w $8a134 */
        wr16(m, a5 - 0x0402u, (uint16_t)(rd16(m, a5 - 0x0402u) - 1u)); /* 0x08A130 subq.w #$1, -$402(a5) */
    }
    if ((pad & 0x02u) != 0u) {                      /* 0x08A134..0x08A13A btst.b #$1, -$6a8(a5) ; beq.w $8a142 */
        wr16(m, a5 - 0x0402u, (uint16_t)(rd16(m, a5 - 0x0402u) + 1u)); /* 0x08A13E addq.w #$1, -$402(a5) */
    }

    btn = rd8(m, a5 - 0x06ACu);                     /* 0x08A142 move.b -$6ac(a5), d0 */
    if ((btn & 0x10u) == 0u) {                      /* 0x08A146..0x08A14A btst.b #$4, d0 ; bne.w $8a152 */
        btn = rd8(m, a5 - 0x06ABu);                 /* 0x08A14E move.b -$6ab(a5), d0 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | btn;

    if ((btn & 0x01u) != 0u) {                      /* 0x08A152..0x08A156 btst.b #$0, d0 ; beq.w $8a15e */
        wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) - 1u); /* 0x08A15A subq.l #$1, -$410(a5) */
    }
    if ((btn & 0x02u) != 0u) {                      /* 0x08A15E..0x08A162 btst.b #$1, d0 ; beq.w $8a16a */
        wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) + 1u); /* 0x08A166 addq.l #$1, -$410(a5) */
    }
    if ((btn & 0x04u) != 0u) {                      /* 0x08A16A..0x08A16E btst.b #$2, d0 ; beq.w $8a17a */
        wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) - 0x32u); /* 0x08A172 subi.l #$32, -$410(a5) */
    }
    if ((btn & 0x08u) != 0u) {                      /* 0x08A17A..0x08A17E btst.b #$3, d0 ; beq.w $8a18a */
        wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) + 0x32u); /* 0x08A182 addi.l #$32, -$410(a5) */
    }

    d0 = (int32_t)rd32(m, a5 - 0x0408u);            /* 0x08A18A move.l -$408(a5), d0 */
    d1 = (int32_t)rd32(m, a5 - 0x0410u);            /* 0x08A18E move.l -$410(a5), d1 */
    if (d1 < 1) {                                   /* 0x08A192..0x08A198 cmpi.l #$1, d1 ; bge.w $8a19e */
        d1 = d0;                                    /* 0x08A19C move.l d0, d1 */
    }
    if (d1 > d0) {                                  /* 0x08A19E..0x08A1A0 cmp.l d0, d1 ; ble.w $8a1a6 */
        d1 = 1;                                     /* 0x08A1A4 moveq #$1, d1 */
    }
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    wr32(m, a5 - 0x0410u, (uint32_t)d1);            /* 0x08A1A6 move.l d1, -$410(a5) */
    r->a[7] += 4u;                                  /* 0x08A1AA rts */
    return 0;
}
