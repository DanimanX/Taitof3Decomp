/* partial 0x08F7FE: advance credit/continue step at A5+0x2FDC when A5+0x2FE0 is set, and draw prompt strings via 0x08F8FA (or sprites if ROM 0x1FFFFE == 1). */
#include "pb_auto.h"

/* ROM 0x08F8FA: iterate null-terminated string pointer list at A0, calling Pb_08A8A8 and stepping Y (D1) by 0x10. */
static int sub_08F8FA(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint32_t a0 = r->a[0];
        uint32_t d2 = rd32(m, a0);                      /* 0x08F8FA move.l (a0)+, d2 */
        r->a[0] = a0 + 4u;
        r->d[2] = d2;
        if (d2 == 0u) {                                 /* 0x08F8FC beq.b $8f918 */
            r->a[7] += 4u;                              /* 0x08F918 rts */
            return 0;
        }
        push_long(m, r, r->a[0]);                       /* 0x08F8FE movem.l a0, -(a7) */
        r->a[0] = d2;                                   /* 0x08F902 movea.l d2, a0 */
        r->d[2] = set_word(d2, 0x0126u);                /* 0x08F904 move.w #$126, d2 */
        push_long(m, r, 0x0008F90Eu);                   /* 0x08F908 jsr $8a8a8.l */
        if (Pb_08A8A8(m, r) != 0) {
            return -1;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x0010u)); /* 0x08F90E addi.w #$10, d1 */
        r->a[0] = rd32(m, r->a[7]);                     /* 0x08F912 movem.l (a7)+, a0 */
        r->a[7] += 4u;
    }
}

int Pb_08F7FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t ptr;

    if (rd8(m, a5 + 0x2FE0u) != 0u) {                   /* 0x08F7FE..0x08F802 tst.b $2fe0(a5) ; beq.b $8f81a */
        wr8(m, a5 + 0x2FE0u, 0u);                       /* 0x08F804 sf.b $2fe0(a5) */
        idx = (uint16_t)(rd16(m, a5 + 0x2FDCu) + 1u);   /* 0x08F808 addq.w #$1, $2fdc(a5) */
        wr16(m, a5 + 0x2FDCu, idx);
        if ((int16_t)idx >= 0x000A) {                   /* 0x08F80C..0x08F812 cmpi.w #$a, $2fdc(a5) ; blt.b $8f81a */
            /* 0x08F814 (no capture reaches it yet, not counted) */
            wr16(m, a5 + 0x2FDCu, 0x0009u);
        }
    }

    if (rd16(m, 0x001FFFFEu) == 1u) {                   /* 0x08F81A..0x08F822 cmpi.w #$1, $1ffffe.l ; bne.w $8f8a2 */
        /* 0x08F826 (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0000u);
        push_word(m, r, 0x014Bu);
        push_word(m, r, 0x0018u);
        push_word(m, r, 0x00CCu);
        push_word(m, r, 0x0000u);
        push_long(m, r, 0x00014B60u);
        push_long(m, r, 0x0008F846u);
        if (Pb_002A70(m, r) != 0) {
            return -1;
        }
        r->a[7] += 14u;
        r->a[0] = 0x0008F87Au;
        idx = rd16(m, a5 + 0x2FDCu);
        ptr = rd32(m, 0x0008F87Au + (uint32_t)((int16_t)idx * 4));
        r->d[0] = ptr;
        if (ptr != 0u) {
            push_word(m, r, 0x0000u);
            push_word(m, r, 0x014Bu);
            push_word(m, r, 0x0038u);
            push_word(m, r, 0x00A4u);
            push_word(m, r, 0x0000u);
            push_long(m, r, ptr);
            push_long(m, r, 0x0008F874u);
            if (Pb_002A70(m, r) != 0) {
                return -1;
            }
            r->a[7] += 14u;
        }
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x00BCu);               /* 0x08F8A2 move.w #$bc, d0 */
    r->d[1] = set_word(r->d[1], 0x0018u);               /* 0x08F8A6 move.w #$18, d1 */
    r->a[0] = 0x0008FAD4u;                              /* 0x08F8AA lea.l $8fad4.l, a0 */
    push_long(m, r, 0x0008F8B4u);                       /* 0x08F8B0 bsr.w $8f8fa */
    if (sub_08F8FA(m, r) != 0) {
        return -1;
    }

    r->a[0] = 0x0008F8D2u;                              /* 0x08F8B4 lea.l $8f8d2(pc), a0 */
    idx = rd16(m, a5 + 0x2FDCu);                        /* 0x08F8B8 move.w $2fdc(a5), d0 */
    ptr = rd32(m, 0x0008F8D2u + (uint32_t)((int16_t)idx * 4)); /* 0x08F8BC move.l (a0, d0.w * 4), d0 */
    r->d[0] = ptr;
    if (ptr != 0u) {                                    /* 0x08F8C0 beq.b $8f8d0 */
        r->a[0] = ptr;                                  /* 0x08F8C2 movea.l d0, a0 */
        r->d[0] = set_word(ptr, 0x00B4u);               /* 0x08F8C4 move.w #$b4, d0 */
        r->d[1] = set_word(r->d[1], 0x0040u);           /* 0x08F8C8 move.w #$40, d1 */
        push_long(m, r, 0x0008F8D0u);                   /* 0x08F8CC bsr.w $8f8fa */
        if (sub_08F8FA(m, r) != 0) {
            return -1;
        }
    }

    r->a[7] += 4u;                                      /* 0x08F8D0 rts */
    return 0;
}
