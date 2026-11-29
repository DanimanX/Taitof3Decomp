/* ROM 0x138636: take a free 0x80-byte slot from the 64-entry pool at
 * 0x41B920 (0x0BE034), publish it at A5+0x3722 and initialise it from the
 * 10-byte descriptor at 0x138676: handler-table pointer to +0x44, two words
 * to +0x0C/+0x10, +0x0E/+0x12 cleared, a word to +0x4C, then the first long
 * of the handler table into the slot itself. */
#include "ea_auto.h"

/* 0x0BE034: search the 64-slot pool at 0x41B920 for a slot whose first long
 * is <= 0, starting at the rotating index word 0x41B81A; on success bump the
 * usage counter 0x41B818, link the slot into the 0x41B81C queue, clear its
 * +0x24 and hand it back through the caller's 4-byte result slot at 4(SP).
 * D0-D2/A0-A1 are saved and restored. */
static void s_be034(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];                    /* return address is here */
    const uint32_t slot = e + 4u;                  /* 0x18(a7) after the movem */
    uint32_t a0 = 0x0041B920u;                     /* 0x0BE038 lea.l $41b920.l,a0 */
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, 0x0041B81Au));  /* 0x0BE03E */
    d1 = set_word(r->d[1], 0x003Fu);               /* 0x0BE044 moveq #$3f,d1 */
    for (;;) {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));      /* 0x0BE046 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x003Fu)); /* 0x0BE048 */
        d2 = set_word(r->d[2], (uint16_t)((uint16_t)d0 << 7)); /* 0x0BE04C/0x0BE04E */
        if ((int32_t)rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2) <= 0)
            break;                                 /* 0x0BE050 tst.l ; ble.b */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));      /* 0x0BE056 dbra d1 */
        if ((uint16_t)d1 == 0xFFFFu) {
            wr32(m, slot, 0u);                     /* 0x0BE05A clr.l $18(a7) */
            r->a[7] = e + 4u;                      /* 0x0BE08A movem.l (a7)+ ; rts */
            return;
        }
    }
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x0BE064 adda.w d2,a0 */
    wr16(m, 0x0041B81Au, (uint16_t)d0);            /* 0x0BE066 */
    wr16(m, 0x0041B818u, (uint16_t)(rd16(m, 0x0041B818u) + 1u)); /* 0x0BE06C */
    d0 = set_word(d0, rd16(m, 0x0041B818u));       /* 0x0BE078 */
    wr32(m, a0 + 0x0024u, 0u);                     /* 0x0BE07E clr.l $24(a0) */
    wr32(m, 0x0041B81Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u, a0); /* 0x0BE082 */
    wr32(m, slot, a0);                             /* 0x0BE086 move.l a0,$18(a7) */
    r->a[7] = e + 4u;                              /* 0x0BE08A movem.l (a7)+ ; rts */
}

int Ea_138636(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a1;

    r->a[7] = sp - 4u;                             /* 0x138636 subq.w #$4,a7 */
    push_long(m, r, 0x13863Eu);                    /* 0x138638 jsr $be034.l */
    s_be034(m, r);
    a1 = rd32(m, r->a[7]);                         /* 0x13863E movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[1] = a1;
    if (a1 == 0u) {                                /* 0x138640 bne.w $138648 */
        /* 0x138644 trap #$5: the ROM takes a privilege-violation exception
         * and retries at 0x138636; no exception path is modelled here. */
        return 0;
    }

    wr32(m, a5 + 0x3722u, a1);                     /* 0x138648 move.l a1,$3722(a5) */
    r->a[0] = 0x00138676u;                         /* 0x13864C lea.l $138676(pc),a0 */
    wr32(m, a1 + 0x0044u, rd32(m, 0x00138676u));   /* 0x138650 move.l (a0),$44(a1) */
    wr16(m, a1 + 0x000Cu, rd16(m, 0x0013867Au));   /* 0x138654 move.w $4(a0),$c(a1) */
    wr16(m, a1 + 0x0010u, rd16(m, 0x0013867Cu));   /* 0x13865A move.w $6(a0),$10(a1) */
    wr16(m, a1 + 0x000Eu, 0u);                     /* 0x138660 clr.w $e(a1) */
    wr16(m, a1 + 0x0012u, 0u);                     /* 0x138664 clr.w $12(a1) */
    wr16(m, a1 + 0x004Cu, rd16(m, 0x0013867Eu));   /* 0x138668 move.w $8(a0),$4c(a1) */
    /* 0x13866E move.l ([$44,a1]),(a1): the pointer just stored at +0x44 */
    wr32(m, a1, rd32(m, rd32(m, a1 + 0x0044u)));
    r->a[7] += 4u;                                 /* 0x138674 rts */
    return 0;
}
