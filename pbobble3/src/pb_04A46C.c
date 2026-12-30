/* ROM 0x04A46C: run active callback slots 0..7 in A5-0x045E/A5-0x044A with saved register contexts at A5-0x042A. */
#include "pb_auto.h"

int Pb_04A46C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = a5 - 0x044Au;
    uint32_t a1 = a5 - 0x042Au;
    uint32_t d6 = rd32(m, a5 - 0x045Eu);
    uint32_t d7 = 0u;

    r->a[7] = save_sp;                              /* 0x04A46C movem.l d0/d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[6]);
    wr32(m, save_sp + 8u, r->d[7]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);

    for (;;) {                                      /* 0x04A47E..0x04A4C4 */
        uint32_t slot_off;
        uint32_t fn_ptr;

        wr16(m, a5 - 0x045Au, (uint16_t)d7);        /* 0x04A47E move.w d7, -$45a(a5) */
        if ((d6 & (1u << (d7 & 31u))) != 0u) {      /* 0x04A482..0x04A484 btst.l d7, d6 ; beq.b $4a4be */
            slot_off = (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 4);
            fn_ptr = rd32(m, a0 + slot_off);        /* 0x04A486 move.l (a0, d7.w * 4), d0 */
            if (fn_ptr != 0u) {                     /* 0x04A48A beq.b $4a4be */
                uint32_t inner_sp = save_sp - 16u;
                uint32_t ctx_ptr = a1 + (d7 << 6);
                uint32_t ea;
                uint32_t target;
                int i;
                int rc;

                wr32(m, a5 - 0x0456u, fn_ptr);      /* 0x04A48C move.l d0, -$456(a5) */
                wr32(m, a5 - 0x0452u, ctx_ptr);     /* 0x04A490..0x04A496 move.l d7, d0 ; lsl.l #$6, d0 ; add.l a1, d0 ; move.l d0, -$452(a5) */

                r->a[7] = inner_sp;                 /* 0x04A49A movem.l d6-d7/a0-a1, -(a7) */
                wr32(m, inner_sp + 0u, d6);
                wr32(m, inner_sp + 4u, d7);
                wr32(m, inner_sp + 8u, a0);
                wr32(m, inner_sp + 12u, a1);

                ea = rd32(m, a5 - 0x0452u);         /* 0x04A49E movem.l ([$fbae, a5]), d0-d7/a0-a4/a6 */
                for (i = 0; i < 8; i++) {
                    r->d[i] = rd32(m, ea + (uint32_t)(i * 4));
                }
                for (i = 0; i < 5; i++) {
                    r->a[i] = rd32(m, ea + 32u + (uint32_t)(i * 4));
                }
                r->a[6] = rd32(m, ea + 52u);

                target = rd32(m, a5 - 0x0456u);     /* 0x04A4A6 jsr ([$fbaa, a5]) */
                push_long(m, r, 0x0004A4ACu);
                switch (target) {
                case 0x00000BA4u:
                    rc = Pb_000BA4(m, r);
                    break;
                case 0x0004A410u:
                    rc = Pb_04A410(m, r);
                    break;
                case 0x0004A434u:
                    rc = Pb_04A434(m, r);
                    break;
                case 0x0004A450u:
                    rc = Pb_04A450(m, r);
                    break;
                default:
                    return -1;
                }
                if (rc < 0) {
                    return rc;
                }

                ea = rd32(m, a5 - 0x0452u);         /* 0x04A4AC movem.l d0-d7/a0-a4/a6, ([$fbae, a5]) */
                for (i = 0; i < 8; i++) {
                    wr32(m, ea + (uint32_t)(i * 4), r->d[i]);
                }
                for (i = 0; i < 5; i++) {
                    wr32(m, ea + 32u + (uint32_t)(i * 4), r->a[i]);
                }
                wr32(m, ea + 52u, r->a[6]);

                d6 = rd32(m, inner_sp + 0u);        /* 0x04A4B4 movem.l (a7)+, d6-d7/a0-a1 */
                d7 = rd32(m, inner_sp + 4u);
                a0 = rd32(m, inner_sp + 8u);
                a1 = rd32(m, inner_sp + 12u);
                r->a[7] = save_sp;

                wr32(m, a0 + slot_off, rd32(m, a5 - 0x044Eu)); /* 0x04A4B8 move.l -$44e(a5), (a0, d7.w * 4) */
            }
        }
        d7 = set_word(d7, (uint16_t)(d7 + 1u));     /* 0x04A4BE addq.w #$1, d7 */
        if ((int16_t)(uint16_t)d7 >= 8) {           /* 0x04A4C0..0x04A4C4 cmpi.w #$8, d7 ; blt.b $4a47e */
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A4C6 movem.l (a7)+, d0/d6-d7/a0-a1 */
    r->d[6] = rd32(m, save_sp + 4u);
    r->d[7] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x04A4CA rts */
    return 0;
}
