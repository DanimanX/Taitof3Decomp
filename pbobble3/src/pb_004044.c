/* ROM 0x004044: queue a 4-byte sound command packet (0x0486, byte, arg) into sound DPRAM ring buffer at 0xC00000 via Pb_003C32 if channel flag A5-0x1B54[id&0x7F] is nonzero. */
#include "pb_auto.h"

int Pb_004044(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d0w;
    uint32_t d0;
    uint32_t a0;
    uint32_t a1;
    uint8_t cmd_byte;
    int rc;

    r->a[7] = save_sp;                              /* 0x004044 movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    d0w = rd16(m, save_sp + 0x18u);                 /* 0x004048 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x00404C movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x004050 movea.l (a0, d0.w * 4), a0 */
    a0 += 1u;                                       /* 0x004054 adda.w #$1, a0 */
    cmd_byte = rd8(m, a0);                          /* 0x004058..0x00405C moveq #0, d0 ; move.b (a0), d0 ; andi.w #$7f, d0 */
    d0 = (uint32_t)(cmd_byte & 0x7Fu);
    a1 = a5 - 0x1B54u;                              /* 0x004060 lea.l -$1b54(a5), a1 */

    if (rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) != 0u) { /* 0x004064..0x004068 tst.b (a1, d0.w) ; beq.b $409a */
        uint32_t a2 = a5 - 0x1AD4u;
        uint16_t d1w;

        a1 = 0x00C00000u;                           /* 0x00406A lea.l $c00000.l, a1 */
        d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x004070..0x004074 move.w $480(a1), d1 ; lsr.w #1, d1 */
        if ((int8_t)rd8(m, save_sp + 0x1Du) < 0) {  /* 0x004076..0x00407A tst.b $1d(a7) ; bpl.b $4082 */
            wr8(m, save_sp + 0x1Du, rd8(m, a0 + 1u)); /* 0x00407C move.b $1(a0), $1d(a7) */
        }
        wr16(m, a2, 0x0486u);                       /* 0x004082..0x004086 lea.l -$1ad4(a5), a2 ; move.w #$486, (a2)+ */
        a2 += 2u;
        wr8(m, a2, cmd_byte);                       /* 0x00408A move.b (a0), (a2)+ */
        a2 += 1u;
        wr8(m, a2, rd8(m, save_sp + 0x1Bu));        /* 0x00408C move.b $1b(a7), (a2)+ */
        a2 += 1u;

        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        push_long(m, r, 0x00004094u);               /* 0x004090 bsr.w $3c32 */
        rc = Pb_003C32(m, r);
        if (rc < 0) {
            return rc;
        }
        d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x004094 add.w d1, d1 */
        wr16(m, r->a[1] + 0x480u, d1w);             /* 0x004096 move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x00409A movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x00409E rts */
    return 0;
}
