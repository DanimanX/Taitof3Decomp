/* ROM 0x02A3F8: note 0x02A3F8 is the final 0x4000 word of the preceding sine table (real entry is 0x02A3FA). Stage background wave/scroll task writing row/line scroll tables at 0x624602 (A3) and 0x62A600 (A4) via Kk_02A182, yielding 1 frame via jsr $A86. */
#include "kk_auto.h"

static int s_run_wave(const f3mem_t *m, f3regs_t *r, int neg_a3)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = 0x00624602u;                                     /* 0x02A40E / 0x02A47E */
    uint32_t a4 = 0x0062A600u;                                     /* 0x02A414 / 0x02A484 */
    uint16_t d0w;
    uint32_t d0;
    int first = 1;
    uint32_t ret_a = neg_a3 ? 0x0002A4A8u : 0x0002A438u;
    uint32_t ret_b = neg_a3 ? 0x0002A4BCu : 0x0002A44Au;
    uint32_t resume_pc = neg_a3 ? 0x0002A47Cu : 0x0002A40Cu;

    r->a[7] += 2u;                                                 /* 0x02A40C / 0x02A47C addq.l #$2, a7 */
    d0w = (uint16_t)(rd16(m, a5 - 0x7EF8u) + 0x0040u);             /* 0x02A41A..0x02A41E / 0x02A48A..0x02A48E */
    r->d[0] = set_word(r->d[0], d0w);
    a3 = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)d0w);          /* 0x02A422 / 0x02A492 adda.w d0, a3 */
    a4 = (uint32_t)((int32_t)a4 + (int32_t)(int16_t)d0w);          /* 0x02A424 / 0x02A494 adda.w d0, a4 */

    r->d[4] = 0x0000004Eu;                                         /* 0x02A426 / 0x02A496 moveq #$4e, d4 */
    r->d[5] = set_word(r->d[5], 0x0800u);                          /* 0x02A428 / 0x02A498 move.w #$800, d5 */

    r->a[7] -= 8u;                                                 /* 0x02A42C / 0x02A49C movem.l d6-d7, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->d[7]);

    for (;;) {
        if (!first) {                                              /* 0x02A430 / 0x02A4A0 bra.b $2a444/$2a4b6 */
            r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);        /* 0x02A432 / 0x02A4A2 move.w d7, d0 */
            push_long(m, r, ret_a);                                /* 0x02A434 / 0x02A4A4 jsr $2a182(pc) */
            if (Kk_02A182(m, r) < 0) {
                return -1;
            }
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                            (int32_t)(int16_t)(uint16_t)r->d[5]);  /* 0x02A438 / 0x02A4A8 muls.w d5, d0 */
            d0 = (d0 >> 16) | (d0 << 16);                          /* 0x02A43A / 0x02A4AA swap d0 */
            d0w = (uint16_t)((int16_t)(uint16_t)d0 >> 8);          /* 0x02A43C / 0x02A4AC asr.w #$8, d0 */
            if (neg_a3) {
                d0w = (uint16_t)(0u - d0w);                        /* 0x02A4AE neg.w d0 */
            }
            d0w = (uint16_t)(d0w & 0x01FFu);                       /* 0x02A43E / 0x02A4B0 andi.w #$1ff, d0 */
            r->d[0] = set_word(d0, d0w);
            wr16(m, a3, d0w);                                      /* 0x02A442 / 0x02A4B4 move.w d0, (a3)+ */
            a3 += 2u;
        }
        first = 0;

        r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);            /* 0x02A444 / 0x02A4B6 move.w d6, d0 */
        push_long(m, r, ret_b);                                    /* 0x02A446 / 0x02A4B8 jsr $2a182(pc) */
        if (Kk_02A182(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)((uint16_t)r->d[0] - 0x4000u);             /* 0x02A44A / 0x02A4BC subi.w #$4000, d0 */
        d0 = (uint32_t)((int32_t)(int16_t)d0w *
                        (int32_t)(int16_t)(uint16_t)r->d[5]);      /* 0x02A44E / 0x02A4C0 muls.w d5, d0 */
        d0 = (d0 >> 16) | (d0 << 16);                              /* 0x02A450 / 0x02A4C2 swap d0 */
        d0w = (uint16_t)d0;
        if (!neg_a3) {
            d0w = (uint16_t)(0u - d0w);                            /* 0x02A452 neg.w d0 */
        }
        d0w = (uint16_t)(d0w ^ 0x003Fu);                           /* 0x02A454 / 0x02A4C4 eori.w #$3f, d0 */
        r->d[0] = set_word(d0, d0w);
        wr16(m, a4, d0w);                                          /* 0x02A458 / 0x02A4C8 move.w d0, (a4)+ */
        a4 += 2u;

        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 0x0019u)); /* 0x02A45A / 0x02A4CA */
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x00BEu)); /* 0x02A45E / 0x02A4CE */
        r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0040u)); /* 0x02A462 / 0x02A4D2 */

        {
            uint16_t d4w = (uint16_t)((uint16_t)r->d[4] - 1u);     /* 0x02A466 / 0x02A4D6 dbra d4 */
            r->d[4] = set_word(r->d[4], d4w);
            if (d4w == 0xFFFFu) {
                break;
            }
        }
    }

    r->a[3] = a3;
    r->a[4] = a4;
    r->d[6] = rd32(m, r->a[7] + 0u);                               /* 0x02A46A / 0x02A4DA movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 5u)); /* 0x02A46E / 0x02A4DE addq.w #$5, d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 8u)); /* 0x02A470 / 0x02A4E0 addq.w #$8, d7 */

    push_word(m, r, 0x0001u);                                      /* 0x02A404 / 0x02A474 move.w #$1, -(a7) */
    push_long(m, r, resume_pc);                                    /* 0x02A408 / 0x02A478 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_02A3F8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002A3FAu:
        /* 0x02A3FA (no capture reaches it yet, not counted) */
        r->d[6] = 0u;                                              /* 0x02A3FA moveq #$0, d6 */
        r->d[7] = 0u;                                              /* 0x02A3FC moveq #$0, d7 */
        if (rd8(m, r->a[5] - 0x7EFAu) == 0u) {                     /* 0x02A3FE..0x02A402 tst.b -$7efa(a5) ; beq.b $2a474 */
            push_word(m, r, 0x0001u);                              /* 0x02A474 move.w #$1, -(a7) */
            push_long(m, r, 0x0002A47Cu);                          /* 0x02A478 jsr $a86.w */
            r->pc = 0x00000A86u;
            return 0;
        }
        push_word(m, r, 0x0001u);                                  /* 0x02A404 move.w #$1, -(a7) */
        push_long(m, r, 0x0002A40Cu);                              /* 0x02A408 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    case 0x0002A40Cu:
        return s_run_wave(m, r, 0);
    case 0x0002A47Cu:
        return s_run_wave(m, r, 1);
    default:
        return -1;
    }
}
