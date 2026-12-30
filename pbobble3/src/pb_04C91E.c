/* ROM 0x04C91E: advance cyclic palette timer A5+0x2EF2 once per frame change (A5-0x622 != A5+0x2EFA) when A5+0x2F24 is nonzero. */
#include "pb_auto.h"

int Pb_04C91E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t frame;

    r->a[7] = save_sp;                              /* 0x04C91E movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    frame = rd16(m, a5 - 0x0622u);                  /* 0x04C922 move.w -$622(a5), d0 */
    if (frame != rd16(m, a5 + 0x2EFAu)) {           /* 0x04C926..0x04C92A cmp.w $2efa(a5), d0 ; beq.b $4c974 */
        wr16(m, a5 + 0x2EFAu, frame);               /* 0x04C92C move.w d0, $2efa(a5) */
        if (rd8(m, a5 + 0x2F24u) != 0u) {           /* 0x04C930..0x04C934 tst.b $2f24(a5) ; beq.w $4c974 */
            uint16_t cnt = (uint16_t)(rd16(m, a5 + 0x2EF2u) - 1u); /* 0x04C938 subq.w #$1, $2ef2(a5) */
            wr16(m, a5 + 0x2EF2u, cnt);
            if ((int16_t)cnt < 0) {                 /* 0x04C93C bpl.b $4c974 */
                uint16_t d0w;                       /* 0x04C93E..0x04C96A (no capture reaches it yet, not counted) */
                uint32_t a0;

                wr16(m, a5 + 0x2EF2u, rd16(m, a5 + 0x2EF6u)); /* 0x04C93E move.w $2ef6(a5), $2ef2(a5) */
                d0w = (uint16_t)(rd16(m, a5 + 0x2EF4u) + 1u); /* 0x04C944..0x04C948 move.w $2ef4(a5), d0 ; addq.w #1, d0 */
                if ((int16_t)d0w >= (int16_t)rd16(m, a5 + 0x2EF8u)) { /* 0x04C94A..0x04C94E cmp.w $2ef8(a5), d0 ; blt.b $4c952 */
                    d0w = 0u;                       /* 0x04C950 clr.w d0 */
                }
                wr16(m, a5 + 0x2EF4u, d0w);         /* 0x04C952 move.w d0, $2ef4(a5) */
                a0 = a5 + 0x2E6Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)(d0w << 2); /* 0x04C956..0x04C95C */
                push_word(m, r, rd16(m, a5 + 0x2EF0u)); /* 0x04C95E move.w $2ef0(a5), -(a7) */
                push_word(m, r, 0u);                /* 0x04C962 clr.w -(a7) */
                push_long(m, r, rd32(m, a5 + 0x2EECu)); /* 0x04C964 move.l $2eec(a5), -(a7) */
                push_long(m, r, a0);                /* 0x04C968 move.l a0, -(a7) */
                return -1;                          /* 0x04C96A jsr 0x002E32 (no capture reaches it yet, not counted) */
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C974 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x04C978 rts */
    return 0;
}
