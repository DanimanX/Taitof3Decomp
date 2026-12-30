/* ROM 0x08C33C: clear or set bit 13 (0x2000) across tilemap words arg1..arg2 on layer arg0 depending on arg3. */
#include "pb_auto.h"

/* ROM 0x08BB36: compute tilemap base address A0 for layer D0.w & 7 at word offset D1.w plus A5-0x626. */
static int sub_08BB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 7u);         /* 0x08BB36 andi.w #$7, d0 */
    uint32_t a0 = rd32(m, 0x08BB4Cu + (uint32_t)d0 * 4u); /* 0x08BB3A movea.l $8bb4c(pc, d0.w*4), a0 */
    int16_t d1 = (int16_t)(r->d[1] & 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BB42 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)d1;                    /* 0x08BB46 adda.w d1, a0 */
    a0 += (uint32_t)(int32_t)d1;                    /* 0x08BB48 adda.w d1, a0 */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB4A rts */
    return 0;
}

int Pb_08C33C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08C33C link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint16_t arg0, arg1, arg2, arg3, d7w;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08C340 movem.l d0-d1/d6-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x08C344 move.w $8(a6), d0 */
    arg1 = rd16(m, a6_frame + 0x0Au);               /* 0x08C348 move.w $a(a6), d1 */
    arg2 = rd16(m, a6_frame + 0x0Cu);               /* 0x08C34C move.w $c(a6), d7 */
    arg3 = rd16(m, a6_frame + 0x0Eu);

    r->d[0] = set_word(r->d[0], arg0);
    r->d[1] = set_word(r->d[1], arg1);
    r->d[7] = set_word(r->d[7], arg2);
    push_long(m, r, 0x0008C354u);                   /* 0x08C350 bsr.w $8bb36 */
    sub_08BB36(m, r);

    d7w = (uint16_t)(arg2 - arg1);                  /* 0x08C354 sub.w d1, d7 */
    if (arg3 == 0u) {                               /* 0x08C356..0x08C35A tst.w $e(a6) ; bne.b $8c36c */
        for (;;) {                                  /* 0x08C35C..0x08C366 */
            uint16_t v = (uint16_t)(rd16(m, r->a[0]) & 0xDFFFu);
            wr16(m, r->a[0], v);
            r->a[0] += 2u;
            if (d7w == 0u) {
                break;
            }
            d7w--;
        }
    } else {
        for (;;) {                                  /* 0x08C36C..0x08C376 */
            uint16_t v = (uint16_t)(rd16(m, r->a[0]) | 0x2000u);
            wr16(m, r->a[0], v);
            r->a[0] += 2u;
            if (d7w == 0u) {
                break;
            }
            d7w--;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C37A movem.l (a7)+, d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C37E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C380 rts */
    return 0;
}
