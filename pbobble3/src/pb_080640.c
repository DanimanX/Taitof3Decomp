/* ROM 0x080640: clear A5-0x1B58 and stop all active sound channels via 0x003EAC. */
#include "pb_auto.h"

/* ROM 0x003EAC: stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003EB0 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC moveq #$0, d3 */
    r->d[0] = 0u;                                   /* 0x003EBE moveq #$0, d0 */
    d2w = 0x007Fu;                                  /* 0x003EC0 moveq #$7f, d2 */
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003EC2 lea.l -$1b54(a5), a2 */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);             /* 0x003EC6 move.b (a2, d3.w), d4 */

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {                            /* 0x003ECA beq.b $3ef0 */
            wr8(m, a2 + idx, 0u);                   /* 0x003ECC clr.b (a2, d3.w) */

            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 move.w #$486, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003ED8 move.b d4, (a2)+ */
            a2 += 1u;
            wr8(m, a2, 0u);                         /* 0x003EDA move.b #$0, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 move.w #$382, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003EEA move.b d4, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;                     /* 0x003EF2 dbra d2, $3ec2 */
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 rts */
    return 0;
}

int Pb_080640(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    wr8(m, a5 - 0x1B58u, 0u);                       /* 0x080640 clr.b -$1b58(a5) */
    push_long(m, r, 0x0008064Au);                   /* 0x080644 jsr $3eac.l */
    rc = sub_003EAC(m, r);
    if (rc < 0) return rc;
    r->a[7] += 4u;                                  /* 0x08064A rts */
    return 0;
}
