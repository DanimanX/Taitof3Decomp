/* ROM 0x04C6A2: if bit 6 of flag byte A5+0x2E68 is set, run all active callbacks in the 4-slot table at A5+0x2DA8 via 0x04C702. */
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

/* ROM 0x04C702: save D0-D7/A0-A4 and invoke non-zero callbacks across the 4 0x30-byte slots at A5+0x2DA8. */
static int sub_04C702(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 52u;
    int i;

    r->a[7] = save_sp;                              /* 0x04C702 movem.l d0-d7/a0-a4, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)i * 4u, r->d[i]);
    }
    for (i = 0; i < 5; i++) {
        wr32(m, save_sp + 32u + (uint32_t)i * 4u, r->a[i]);
    }

    r->a[4] = r->a[5] + 0x2DA8u;                    /* 0x04C706 lea.l $2da8(a5), a4 */
    r->d[7] = set_word(r->d[7], 3u);                /* 0x04C70A move.w #$3, d7 */

    for (;;) {
        uint32_t fn;
        uint16_t cnt;

        r->a[7] -= 4u;                              /* 0x04C70E movem.l d7, -(a7) */
        wr32(m, r->a[7], r->d[7]);

        fn = rd32(m, r->a[4]);                      /* 0x04C712 move.l (a4), d0 */
        r->d[0] = fn;
        if (fn != 0u) {                             /* 0x04C714 beq.b $4c71a */
            r->a[0] = fn;                           /* 0x04C716 movea.l d0, a0 */
            push_long(m, r, 0x0004C71Au);           /* 0x04C718 jsr (a0) */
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
        }

        r->d[7] = rd32(m, r->a[7]);                 /* 0x04C71A movem.l (a7)+, d7 */
        r->a[7] += 4u;
        r->a[4] += 0x30u;                           /* 0x04C71E lea.l $30(a4), a4 */
        cnt = (uint16_t)(r->d[7] - 1u);             /* 0x04C722 dbra d7, $4c70e */
        r->d[7] = set_word(r->d[7], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    for (i = 0; i < 8; i++) {                       /* 0x04C726 movem.l (a7)+, d0-d7/a0-a4 */
        r->d[i] = rd32(m, save_sp + (uint32_t)i * 4u);
    }
    for (i = 0; i < 5; i++) {
        r->a[i] = rd32(m, save_sp + 32u + (uint32_t)i * 4u);
    }
    r->a[7] = sp + 4u;                              /* 0x04C72A rts */
    return 0;
}

int Pb_04C6A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint16_t d0, d1;
    uint8_t byte_val;

    r->a[7] = save_sp;                              /* 0x04C6A2 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    a0 = a5 + 0x2E68u;                              /* 0x04C6A6 lea.l $2e68(a5), a0 */
    push_word(m, r, 6u);                            /* 0x04C6AA move.w #$6, -(a7) */
    d0 = rd16(m, r->a[7]);                          /* 0x04C6AE move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1 = (uint16_t)(d0 >> 3);                       /* 0x04C6B0..0x04C6B2 move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x04C6B4 adda.w d1, a0 */
    d0 &= 7u;                                       /* 0x04C6B6 andi.w #$7, d0 */
    byte_val = rd8(m, a0);                          /* 0x04C6BA btst.l d0, (a0) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C6BC movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    if ((byte_val & (uint8_t)(1u << (d0 & 7u))) != 0u) { /* 0x04C6C0 beq.b $4c6c6 */
        push_long(m, r, 0x0004C6C6u);               /* 0x04C6C2 jsr $4c702(pc) */
        if (sub_04C702(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] = sp + 4u;                              /* 0x04C6C6 rts */
    return 0;
}
