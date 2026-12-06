/* ROM 0x0BC53C: initialize projectile/hazard object with palette group 0x18, mode 4 (0x01BE54), and sound 0xAE. */
/* Fixed: h_01BC70 now writes its movem.l d0-d2/a0 frame (0x01BC70) and the
 * missing 0x0BC54C move.w (a7),d0 is done (D0 holds the slot at 0x0F42E6). */
#include "bb_auto.h"

/* ROM 0x01BC70: return cached palette slot for group SP+4, or 0 if cache is full. */
static int h_01BC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group;
    uint8_t slot;

    r->a[7] = sp - 16u;                        /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    group = rd16(m, r->a[7] + 0x14u);          /* 0x01BC74 move.w $14(a7),d1 */
    slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group);

    if (slot == 0u) {
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u)
            return -1;                         /* 0x01BCC0 Line-A 0xA01F */
        wr16(m, r->a[7] + 0x14u, 0u);          /* 0x01BCD0 move.w #0,$14(a7) */
    } else {
        wr16(m, r->a[7] + 0x14u, slot);        /* 0x01BCCA move.w d2,$14(a7) */
    }
    r->a[7] = sp + 4u;                         /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 ; rts */
    return 0;
}

int Bb_0BC53C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], saved_d0 = r->d[0];
    uint16_t slot;

    push_long(m, r, saved_d0);                 /* 0x0BC53C move.l d0,-(a7) */
    push_long(m, r, 0x000BC5F6u);              /* 0x0BC53E pea $bc5f6(pc) */
    push_word(m, r, 0x18u);                    /* 0x0BC542 move.w #$18,-(a7) */
    push_long(m, r, 0x000BC54Cu);              /* 0x0BC546 jsr $1bc70 */
    if (h_01BC70(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                   /* 0x0BC54C move.w (a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | slot;
    r->a[7] += 6u;                             /* 0x0BC54E */
    if (slot == 0u) {                          /* 0x0BC552-0x0BC554 */
        wr32(m, a6, 0u);                       /* 0x0BC556 clr.l (a6) */
        goto out;
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)slot);         /* 0x0BC55C */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);         /* 0x0BC560 */
    wr8(m, a6 + 3u, 0xC0u);                    /* 0x0BC564 */
    wr8(m, a6 + 0x0Fu, 1u);                    /* 0x0BC56A */
    wr16(m, a6 + 0x18u, 0x797Au);              /* 0x0BC570 */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0BC576 */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0BC57C */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E6Au) - 0x10u)); /* 0x0BC580-0x0BC586 */
    wr16(m, a6 + 0x60u, 1u);                   /* 0x0BC58C */
    wr16(m, a6 + 0x66u, 0u);                   /* 0x0BC592 */
    wr16(m, a6 + 0x68u, 1u);                   /* 0x0BC596 */
    if ((int16_t)rd16(m, a6 + 6u) > 0x00A0) {  /* 0x0BC59C-0x0BC5A2 cmpi.w #$a0,$6(a6) ; ble */
        wr16(m, a6 + 0x68u, (uint16_t)-1);     /* 0x0BC5A4 neg.w $68(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0BC5A8 bset #0,$3(a6) */
    }
    push_long(m, r, a6);                       /* 0x0BC5AE */
    push_word(m, r, 4u);                       /* 0x0BC5B0 */
    push_long(m, r, 0x000BC5BAu);              /* 0x0BC5B4 jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0BC5BA */
    if (rd8(m, a5 - 0x7E62u) != 0u ||          /* 0x0BC5BE */
        rd8(m, a5 + 0x021Cu) == 0u ||          /* 0x0BC5C4 */
        rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x0BC5CA */
        wr16(m, a5 - 0x32B4u, 0xAEu);          /* 0x0BC5E0 */
        push_word(m, r, 0xAEu);                /* 0x0BC5E6 */
        push_long(m, r, 0x000BC5F0u);          /* 0x0BC5EA jsr $f42e6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0BC5F0 */
    }
out:
    r->d[0] = saved_d0;                        /* 0x0BC5F2 move.l (a7)+,d0 */
    r->a[7] += 8u;                             /* +4 save +4 rts */
    return 0;
}
