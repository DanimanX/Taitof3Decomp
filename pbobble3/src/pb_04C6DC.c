/* ROM 0x04C6DC: set A4 to slot arg2 (0x30-byte stride at A5+0x2DA8) and invoke callback arg0 with D0-D7/A0-A4 preserved. */
#include "pb_auto.h"

/* ROM 0x04C6C8: clear the callback pointers in all 4 slots at A5+0x2DA8. */
static int sub_04C6C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[5] + 0x2DA8u;                /* 0x04C6C8 lea.l $2da8(a5), a4 */
    uint16_t d7 = 3u;                               /* 0x04C6CC move.w #$3, d7 */

    for (;;) {
        wr32(m, a4, 0u);                            /* 0x04C6D0 clr.l (a4) */
        a4 += 0x30u;                                /* 0x04C6D2 lea.l $30(a4), a4 */
        d7 = (uint16_t)(d7 - 1u);                   /* 0x04C6D6 dbra d7, $4c6d0 */
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    r->a[4] = a4;
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                                  /* 0x04C6DA rts */
    return 0;
}

static int init_slot_common(const f3mem_t *m, f3regs_t *r, uint16_t w4, uint16_t w8, uint32_t next_fn)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = (uint16_t)r->d[0];
    uint32_t v18 = 0x00040000u;
    uint32_t v1c = 0xFFFFC000u;

    wr32(m, a4 + 0x18u, v18);                       /* 0x04C72C / 0x04C7C2 */
    wr32(m, a4 + 0x1Cu, v1c);
    wr16(m, a4 + 0x2Cu, d0);
    if (d0 != 0u) {
        wr32(m, a4 + 0x18u, (uint32_t)(-(int32_t)v18));
        wr32(m, a4 + 0x1Cu, (uint32_t)(-(int32_t)v1c));
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x04u, w4);
    wr16(m, a4 + 0x08u, w8);
    wr32(m, a4 + 0x10u, 0u);
    wr32(m, a4 + 0x14u, 0u);
    wr32(m, a4 + 0x28u, 0u);
    wr32(m, a4 + 0x00u, next_fn);
    r->a[7] += 4u;                                  /* rts */
    return 0;
}

/* ROM 0x04C72C: initialize slot A4 for mode 1 (bounds 0xDF / 0x10) and set callback 0x12E0FE. */
static int sub_04C72C(const f3mem_t *m, f3regs_t *r)
{
    return init_slot_common(m, r, 0x00DFu, 0x0010u, 0x0012E0FEu);
}

/* ROM 0x04C7C2: initialize slot A4 for mode 2 (bounds 0x10 / 0xDF) and set callback 0x12E194. */
static int sub_04C7C2(const f3mem_t *m, f3regs_t *r)
{
    return init_slot_common(m, r, 0x0010u, 0x00DFu, 0x0012E194u);
}

/* ROM 0x04C858: reset cached flag word A5+0x2E6A to 0xFFFF. */
static int sub_04C858(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x2E6Au, 0xFFFFu);            /* 0x04C858 move.w #$ffff, $2e6a(a5) */
    r->a[7] += 4u;                                  /* 0x04C85E rts */
    return 0;
}

int Pb_04C6DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 52u;
    uint16_t slot;
    uint32_t d7, fn;
    int i;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04C6DC link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x04C6E0 movem.l d0-d7/a0-a4, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)i * 4u, r->d[i]);
    }
    for (i = 0; i < 5; i++) {
        wr32(m, save_sp + 32u + (uint32_t)i * 4u, r->a[i]);
    }

    slot = rd16(m, a6_frame + 0x0Cu);               /* 0x04C6E4 move.w $c(a6), d7 */
    d7 = (uint32_t)slot * 0x0030u;                  /* 0x04C6EC mulu.w #$30, d7 */
    r->d[7] = d7;
    r->a[4] = r->a[5] + 0x2DA8u + (uint32_t)(int32_t)(int16_t)(uint16_t)d7; /* 0x04C6E8..0x04C6F0 */

    fn = rd32(m, a6_frame + 8u);                    /* 0x04C6F4 jsr ([$8, a6]) */
    push_long(m, r, 0x0004C6FAu);
    if (fn == 0x0004C6C8u) {
        if (sub_04C6C8(m, r) < 0) return -1;
    } else if (fn == 0x0004C72Cu) {
        if (sub_04C72C(m, r) < 0) return -1;
    } else if (fn == 0x0004C7C2u) {
        if (sub_04C7C2(m, r) < 0) return -1;
    } else if (fn == 0x0004C858u) {
        if (sub_04C858(m, r) < 0) return -1;
    } else {
        return -1;
    }

    for (i = 0; i < 8; i++) {                       /* 0x04C6FA movem.l (a7)+, d0-d7/a0-a4 */
        r->d[i] = rd32(m, save_sp + (uint32_t)i * 4u);
    }
    for (i = 0; i < 5; i++) {
        r->a[i] = rd32(m, save_sp + 32u + (uint32_t)i * 4u);
    }
    r->a[6] = rd32(m, a6_frame);                    /* 0x04C6FE unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04C700 rts */
    return 0;
}
